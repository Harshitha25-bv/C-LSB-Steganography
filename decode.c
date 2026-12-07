#include<stdio.h>
#include "decode.h"
#include<string.h>

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if(strstr(argv[2],".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Invalid stego image file. It should be .bmp file\n");
        return e_failure;
    }
    if(argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded";
    }
    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image,54,SEEK_SET);
    return e_success;
}

Status decode_int_from_image(int *data, FILE *fptr_stego_image)
{
    char image_buffer[32];
    fread(image_buffer,32,1,fptr_stego_image);
    *data = 0;
    for(int i = 0; i < 32; i++)
    {
        *data = *data | ((image_buffer[i] & 1) << i);
    }
    return e_success;
}

Status decode_char_from_image(char *data, char *image_buffer)
{
    *data = 0;
    for(int i = 0; i < 8; i++)
    {
        *data = *data | ((image_buffer[i] & 1) << i);
    }
    return e_success;
}

Status decode_string_from_image(char *data, int size, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i = 0; i < size; i++)
    {
        fread(image_buffer,8,1,fptr_stego_image);
        decode_char_from_image(&data[i],image_buffer);
    }
    data[size] = '\0';
    return e_success;
}

Status decode_magic_string(char *magic_string, int size, DecodeInfo *decInfo)
{
    if(decode_string_from_image(magic_string,size,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

Status decode_size_extn(int *size, DecodeInfo *decInfo)
{
    if(decode_int_from_image(size,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

Status decode_secret_file_extn(char *file_extn, int size, DecodeInfo *decInfo)
{
    if(decode_string_from_image(file_extn,size,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

Status decode_size_secret_data(long *file_size, DecodeInfo *decInfo)
{
    int size;
    if(decode_int_from_image(&size,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    *file_size = size;
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char data[decInfo->size_secret_file+1];
    if(decode_string_from_image(data,decInfo->size_secret_file,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    fwrite(data,decInfo->size_secret_file,1,decInfo->fptr_output);
    return e_success;
}

Status close_decode_files(DecodeInfo *decInfo)
{
    fclose(decInfo->fptr_stego_image);
    if(decInfo->fptr_output != NULL)
    {
        fclose(decInfo->fptr_output);
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    int magic_string_size;
    int extension_size;
    char magic_string[30];
    char file_extn[MAX_FILE_SUFFIX];
    if(open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }
    if(skip_bmp_header(decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    if(decode_int_from_image(&magic_string_size,decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    if(decode_magic_string(magic_string,magic_string_size,decInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Enter the magic string to be used for decoding: ");
    scanf(" %[^\n]",decInfo->MAGIC_STRING);
    if(strcmp(magic_string,decInfo->MAGIC_STRING) != 0)
    {
        printf("ERROR: Magic string does not match\n");
        return e_failure;
    }
    if(decode_size_extn(&extension_size,decInfo) == e_failure)
    {
        return e_failure;
    }
    if(decode_secret_file_extn(file_extn,extension_size,decInfo) == e_failure)
    {
        return e_failure;
    }
    strcpy(decInfo->extn_secret_file,file_extn);
    if(decode_size_secret_data(&decInfo->size_secret_file,decInfo) == e_failure)
    {
        return e_failure;
    }
    if(strstr(decInfo->output_fname,".") == NULL)
    {
    strcpy(decInfo->output_file_name,decInfo->output_fname);
    strcat(decInfo->output_file_name,decInfo->extn_secret_file);
    decInfo->output_fname=decInfo->output_file_name;
    }
    decInfo->fptr_output = fopen(decInfo->output_fname,"w");
    if(decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",decInfo->output_fname);
        return e_failure;
    }
    if(decode_secret_file_data(decInfo) == e_failure)
    {
        return e_failure;
    }
    close_decode_files(decInfo);
    return e_success;
}