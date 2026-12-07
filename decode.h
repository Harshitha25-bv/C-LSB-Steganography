#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 20

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE *fptr_output;

    char MAGIC_STRING[30];

    char extn_secret_file[MAX_FILE_SUFFIX];
    long size_secret_file;
    char output_file_name[100];

} DecodeInfo;


/* Decoding function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/* Skip BMP header */
Status skip_bmp_header(FILE *fptr_stego_image);

/* Decode integer from image */
Status decode_int_from_image(int *data, FILE *fptr_stego_image);

/* Decode magic string */
Status decode_magic_string(char *magic_string, int size, DecodeInfo *decInfo);

/* Decode a string from image */
Status decode_string_from_image(char *data, int size, FILE *fptr_stego_image);

/* Decode a single character from image */
Status decode_char_from_image(char *data, char *image_buffer);

/* Decode size of secret file extension */
Status decode_size_extn(int *size, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(char *file_extn, int size, DecodeInfo *decInfo);

/* Decode size of secret file data */
Status decode_size_secret_data(long *file_size, DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Close all files */
Status close_decode_files(DecodeInfo *decInfo);

#endif