#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

int main(int argc, char **argv)
{
    //Validating - atleast 3 CLAs must be passed by the user --> [>=3 or <3 CLAs]
    if (argc < 2)
    {
        printf("Error: Invalid number of arguments\n");
        printf("Please use the following format to run the program:\n");
        printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego_img.bmp]\n");
        printf("For decoding: ./a.out -d stego_img.bmp [output.txt]\n");
        return 1;
    }

    if(strcmp(argv[1], "-e") == 0)
    {
        if(argc < 4)
        {
            printf("Error: Invalid number of arguments\n");
            printf("For Encoding: ./a.out -e beautiful.bmp secret.txt [stego_img.bmp]\n");
            return 1;
        }
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        if(argc < 3)
        {
            printf("Error: Invalid number of arguments\n");
            printf("For Decoding: ./a.out -d stego_img.bmp [output.txt]\n");
            return 1;
        }
    }

    printf("Let's see What you have selected..!\n");

    if (check_operation_type(argv) == e_encode)
    {
        printf("Congrats! You have selected Encode operation\n");
        
        EncodeInfo stegnography;
            
        if(read_and_validate_encode_args(argv, &stegnography) == e_success)
        {
            printf("Read and Validated Encode arguments successfully!\n");
            printf("<--------- Let's Start Encoding --------->\n");
            if(do_encoding(&stegnography) == e_success)
            {
                printf("Encoding done successfully!\n");
            }
            else
            {
                printf("Encoding Failed!\n");
                return -1;
            }
        }
        else
        {
            printf("Failed to read and validate Encode arguments\n");
            return -1;
        }
    }
    else if (check_operation_type(argv) == e_decode)
    {
        printf("Congrats! You have selected Decode operation\n");

        /*Stucture to store all decoding related info*/
        DecodeInfo decInfo;

        /* Read and validate decode command line arguments*/
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("Read and Validated Decode arguments successfully!\n");
            printf("<----------- Let's Start Decoding --------->\n");

            if(do_decoding(&decInfo) == e_success)
            {
                printf("Decoding done successfully!\n");
            }
            else
            {
                printf("Decoding Failed!\n");
                return -1;
            }
        }
        else
        {
            printf("Failed to read and validate Decode arguments\n");
            return -1;
        }
    }
    else
    {
        printf("ERROR: Invalid operation type\n");
        printf("Please use the following format to run the program:\n");
        printf("For encoding: ./a.out -e beautiful.bmp secret.txt [stego_img.bmp]\n");
        printf("For decoding: ./a.out -d stego_img.bmp [output.txt]\n");
        return 1;
    }

    return 0;
}

OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

