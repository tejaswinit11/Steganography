//Including required headers
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

//Buffer size to store one decoded character
#define MAX_SECRET_BUF_SIZE 1

/*8 image bytes are required to decode one character*/
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)

/*Max size of the secret file extension (.txt = 4) */
#define MAX_FILE_SUFFIX 5

/*Structure to store all the info required for decoding*/

typedef struct _DecodeInfo
{
    /* Stego image details */
    char *stego_image_fname; 
    FILE *fptr_stego_image;
    
    /*Output file details*/
    char *output_fname;
    FILE *fptr_output;

    /*Buffer to store the decoded file extension*/
    char extn_secret_file[MAX_FILE_SUFFIX];

    /*Stores the decoded extension size*/
    int extn_size;

    /*Stores the decoded secret file size*/
    int size_secret_file;
    
    /*Buffer to read 8 bytes from the image*/
    char image_data[MAX_IMAGE_BUF_SIZE];

    /*Buffer to store one decoded character*/
    char secret_data[MAX_SECRET_BUF_SIZE];

} DecodeInfo;

/*Reads and validates the command line arguements*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Opens the required files for decoding */
Status open_decode_files(DecodeInfo *decInfo);

/*Performs the complete decoding process*/
Status do_decoding(DecodeInfo *decInfo);

/*Decode one character from the LSBs of 8 image bytes*/
Status decode_byte_from_lsb(char *data, char *image_buffer);

/*Decode Required number of charcters from the image*/
Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo);

/*Decode and verify the magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/*Decode the secret file extension size*/
Status decode_extension_size(int *size, DecodeInfo *decInfo);

/*Decode the secret file extension*/
Status decode_secret_file_extn(DecodeInfo *decInfo);

/*Compare the decoded extension with the output file extension*/
Status compare_file_extn(DecodeInfo *decInfo);

/*Decode the secret file size*/
Status decode_secret_file_size(DecodeInfo *decInfo);

/*Decode the secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);



#endif