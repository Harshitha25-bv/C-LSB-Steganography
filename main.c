/*
Name        : Harshitha Bharadwaj V
Start Date  : 09/09/2026
Title       : LSB Image Steganography
Description : To hide secret information inside an image using LSB technique.
*/

#include<stdio.h>
#include "encode.h"
#include"decode.h"
#include"types.h"
#include<string.h>
#include<stdlib.h>

//This function checks whether to do encoding or decoding based on the command line arguments
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e") == 0)
    {
        printf("Encoding\n");
        return e_encode;
    }
    else if(strcmp(argv[1],"-d") == 0)
    {
        printf("Decoding\n");
        return e_decode;
    }
    else
    {
        printf("Unsupported operation\n");
        return e_unsupported;
    }
}
void print_usage()
{
    printf("Usage:\n");
    printf("Encoding: ./steganography -e <.bmp_file> <secret_file> [output file]\n");
    printf("Decoding: ./steganography -d <.bmp_file> [output file]\n");
}
int main(int argc,char *argv[])
{
    if(argc<2)
    {
    print_usage();
    return 0;
    }
    OperationType res = check_operation_type(argv) ;
    if(res == e_encode)
    {
        if(argc < 4)
        {
            print_usage();
            return 0;
        }   
        //Define the structure variable
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv,&encInfo) == e_success)
        {
            if(do_encoding(&encInfo)==e_success)
            {
                printf("Encoding completed successfully\n");
            }
        }
        else
        {
            printf("Invalid arguments for encoding\n");
            exit(0);
        }
    }
    else if(res == e_decode)
    {
        if(argc < 3)
        {
        print_usage();
        return 0;
        }
        DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv,&decInfo) == e_success)
        {
            if(do_decoding(&decInfo)==e_success)
            {
                printf("Decoding completed successfully\n");
            }
        }
        else
        {
            printf("Invalid arguments for decoding\n");
            exit(0);
        }
    }
    else
    {
        print_usage();
        return 0;
    }
}