//Including Header files
#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    /*Check whether the input file is bmp image*/
    if(strcmp(strchr(argv[2], '.'), ".bmp") == 0 )
    {
        printf("Recieved a proper bmp file\n");
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("Failed to recieve a proper bmp file\n");
        return e_failure;
    }

    /*Check whether the user has passed an output filename*/
    if(argv[3] != NULL )
    {
        printf("Recieved Output file successfully!\n");
        decInfo->output_fname = argv[3];
    }
    else
    {
        printf("Failed to recieve a proper Output file.\n");
        printf("Creating default output file as output.txt\n");

        //Default output file creation
        decInfo->output_fname = "output.txt";
    }

    

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    /*Open the stego image file in read mode*/
    decInfo -> fptr_stego_image = fopen(decInfo -> stego_image_fname, "r");

    /* Check whether the stego image is openend successfully */
    if(decInfo -> fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    /*Open the output file in write mode */
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");

    /*Check whether the output file is opened successfully */
    if(decInfo -> fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);
        return e_failure;
    }

    /*If both files opened successfully*/
    return e_success;

}

Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    /*initially make the decoded character as 0 to avoid garbage values*/
    *data = 0;

    /*Extract one bit from each image byte*/
    for(int i = 0; i < 8; i++)
    {
        /*Place the extracted bit in  its original position*/
        *data = *data | ((image_buffer[i] & 1) << (7 - i)); 
    }

    return e_success;
}

Status decode_data_from_image(char *data, int size, DecodeInfo *decInfo)
{
    /*Decode one character at a time*/
    for (int i = 0; i < size; i++)
    {
        /* Read 8 bytes from the stego image*/
        fread(decInfo -> image_data, 8 , 1, decInfo -> fptr_stego_image);

        /*Decode one char from the 8 bytes*/
        decode_byte_from_lsb(&data[i], decInfo -> image_data);
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];

    /*Decode two characters from the image*/
    decode_data_from_image(magic_string, 2, decInfo);

    /*Add null character to make it a string */
    magic_string[2] = '\0';

    /*Compare the decode magic string with the original*/
    if(strcmp(magic_string, MAGIC_STRING) == 0)
    {
        ////printf("The magic string is %s\n", magic_string); //Debugging purpose
        return e_success;
    }
    else
    {
        //printf("The magic string is %s\n", magic_string);  //Debugging purpose
        return e_failure;
    }
}

Status decode_extension_size(int *size, DecodeInfo *decInfo)
{
    char image_buffer[32];

    /*Initially make the decoded size as 0 to avoid Garbage values*/
    *size = 0;

    /*Read 32 bytes from the image*/
    fread(image_buffer, 32, 1, decInfo -> fptr_stego_image);

    /*Decode one bit-from each image byte*/
    for(int i = 0; i < 32; i++)
    {
        /*Place the extracted bit in  its original position*/
        *size = *size | ((image_buffer[i] & 1) << (31 - i)); 
    }    

    return e_success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    /*Decode the secret file extn from the imahe*/
    decode_data_from_image(decInfo -> extn_secret_file, decInfo -> extn_size, decInfo);

    decInfo -> extn_secret_file[decInfo -> extn_size] = '\0';

    return e_success;
}

Status compare_file_extn(DecodeInfo *decInfo)
{
    /*Get the extension from the output file name*/
    char *extn = strchr(decInfo -> output_fname, '.');

    /*Check whether the output file has an extension*/
    if(extn ==  NULL)
    {
        printf("Output file doesn't have an extension\n");
        return e_failure;
    }

    /*Compare the decoded extension with the output file extension*/
    if(strcmp(extn, decInfo -> extn_secret_file) == 0)
    {
        printf("Output file extension matched Successfully!\n");
        return e_success;
    }
    else
    {
        printf("Output file extension does not match\n");
        return e_failure;
    }
}

Status decode_secret_file_size(DecodeInfo *decInfo)
{
    /*Decode the size of the secret file*/
    decode_extension_size(&decInfo -> size_secret_file, decInfo);

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    /*Decode one char at a time*/
    for(int i = 0; i < decInfo -> size_secret_file; i++)
    {
        /*Read 8 bytes from the stego image*/
        fread(decInfo -> image_data, 8, 1, decInfo -> fptr_stego_image);

        /*Decode one character*/
        decode_byte_from_lsb(decInfo -> secret_data, decInfo -> image_data);

        /*Write the decoded character into the output file*/
        fwrite(decInfo -> secret_data, 1, 1, decInfo -> fptr_output);
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    printf("Let's open the files and do decoding\n ");

    /*Open the required files for decoding*/
    if(open_decode_files(decInfo) == e_success)
    {
        printf("Opened required files in required mode successfully!\n");
    }
    else
    {
        printf("Failed to open required files.\n");
        return e_failure;
    }

    /*Skip the BMP header*/
    fseek(decInfo -> fptr_stego_image, 54, SEEK_SET);

    printf("Start decoding magic string..\n");

    /*Decode the magic string*/
    if(decode_magic_string(decInfo) == e_success)
    {
        printf("Decoded Magic string successfully!\n");
        //printf("The magic string is %s\n", MAGIC_STRING);  //Debugging purpose
    }
    else
    {
        printf("Failed to decode magic string\n");
        //printf("The magic string is not %s\n", MAGIC_STRING); //Debugging purpose
        return e_failure;
    }

    /*Decode the extension size*/
    if(decode_extension_size(&decInfo -> extn_size, decInfo) == e_success)
    {
        printf("Decoded extension size successfully.\n");
    }
    else
    {
        printf("Failed to decode extension size\n");
        return e_failure;
    }

    /*Decode secret file extension*/
    if(decode_secret_file_extn(decInfo) == e_success)
    {
        printf("Decoded secret file extension successfully!\n");
    }
    else
    {
        printf("Failed to decode secret file extension\n");
        return e_failure;
    }

    /*Compare the decoded extension with output file extension*/
    if(compare_file_extn(decInfo) == e_success)
    {
        printf("Extension matched successfully!\n");
    }
    else
    {
        printf("Extension didn't match\n");
        return e_failure;
    }

    /*Decode the secret file size*/
    if(decode_secret_file_size(decInfo) == e_success)
    {
        printf("Decoded secret file size successfully!\n");
    
    }
    else
    {
        printf("Failed to decode secret file size\n");
        return e_failure;
    }

    /*Decode the secret file data*/
    if(decode_secret_file_data(decInfo) == e_success)
    {
        printf("Decoded secret file data successfully!\n");
    }
    else
    {
        printf("Failed to decode secret file data\n");
        return e_failure;
    }

    /*Closing all opened files */
    fclose(decInfo -> fptr_stego_image);
    fclose(decInfo -> fptr_output);

    return e_success;
}


