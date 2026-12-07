#include<stdio.h>
#include "encode.h"
#include<string.h>

//We will read command line arguments and validate them and then store them in the structure variable of type EncodeInfo respectively
//This function returs e_success if all the arguments are valid and return e_failure if any of the argument is invalid 
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strstr(argv[2],".bmp")!=NULL)
    {
        encInfo->src_image_fname=argv[2];
    }
    else
    {
        printf("ERROR: Invalid source image file. It should be .bmp file\n");
        return e_failure;
    }
    if(strstr(argv[3],".")!=NULL)
    {
        encInfo->secret_fname=argv[3];
    }
    else
    {
        printf("ERROR: Invalid secret file name. It should have a file extension\n");
        return e_failure;
    }
    if(argv[4]!=NULL)
    {
        if(strstr((argv[4]),".bmp")!=NULL)
        {
            encInfo->stego_image_fname=argv[4];
        }
        else
        {
            printf("ERROR: Invalid stego image file. It should be a .bmp file\n");
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname="stego.bmp";
    }
    return e_success;
}
//This function returns e_success and e_failure
Status open_files(EncodeInfo *encInfo)
{
    //1.Source Image file
    encInfo->fptr_src_image=fopen(encInfo->src_image_fname,"r");
    if(encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",encInfo->src_image_fname);
        return e_failure;
    }

    //2.Secret file
    encInfo->fptr_secret=fopen(encInfo->secret_fname,"r");
    if(encInfo->fptr_secret == NULL)
    {
    perror("fopen");
    fprintf(stderr,"ERROR: Unable to open file %s\n",encInfo->secret_fname);
    return e_failure;
    }

    //3.Stego image file
    encInfo->fptr_stego_image=fopen(encInfo->stego_image_fname,"w");
    if(encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: Unable to open file %s\n",encInfo->stego_image_fname);
        return e_failure;
    }

    return e_success;
}
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width,height;
    fseek(fptr_image,18,SEEK_SET);
    fread(&width,sizeof(int),1,fptr_image);
    fread(&height,sizeof(int),1,fptr_image);
    return (width*height*3);
}
uint get_file_size(FILE *fptr)
{
    uint size;
    fseek(fptr, 0, SEEK_END);
    size = ftell(fptr);
    rewind(fptr);
    return size;
}
Status check_capacity(EncodeInfo *encInfo)
{
    //Get magic string from user
    printf("Enter the magic string to be used for encoding: ");
    scanf(" %[^\n]",encInfo->MAGIC_STRING);
    //Get magic string size
    int magic_string_size;
    magic_string_size=strlen(encInfo->MAGIC_STRING);
    //Get image capacity
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    //Get secret file extension
    char *extn;
    extn=strrchr(encInfo->secret_fname,'.');
    strcpy(encInfo->extn_secret_file ,extn);
    //Get secret file extension size
    int secret_file_extn_size;
    secret_file_extn_size=strlen(encInfo->extn_secret_file);
    //Get secret file size
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    if(encInfo->size_secret_file == 0)
    {
    printf("ERROR: Secret file is empty\n");
    return e_failure;
    }
    //Calculate required capacity
    int required_capacity;
    required_capacity = (sizeof(int) + magic_string_size + sizeof(int) + secret_file_extn_size + sizeof(int) + encInfo->size_secret_file) * 8;
    //Check capacity
    if(required_capacity <= encInfo->image_capacity)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    fread(header, 54, 1, fptr_src_image);
    fwrite(header, 54, 1, fptr_dest_image);
    return e_success;
}
Status encode_int_to_image(int data, char *image_buffer)
{
    for(int i = 0; i < 32; i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;
        image_buffer[i] = image_buffer[i] | ((data >> i) & 1);
    }
    return e_success;
}
Status encode_size_MS(int size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image(size, image_buffer);
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}
Status encode_char_to_image(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        image_buffer[i] = image_buffer[i] & ~1;
        image_buffer[i] = image_buffer[i] | ((data >> i) & 1);
    }
    return e_success;
}
Status encode_string_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_src_image);
        encode_char_to_image(data[i], image_buffer);
        fwrite(image_buffer, 8, 1, fptr_stego_image);
    }
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    int size;

    size = strlen(magic_string);

    if(encode_string_to_image((char *)magic_string, size,encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}
Status encode_size_extn(int size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image(size, image_buffer);
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    int size;
    size = strlen(file_extn);
    if(encode_string_to_image((char *)file_extn, size, encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}
Status encode_size_secret_data(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo->fptr_src_image);
    encode_int_to_image(file_size, image_buffer);
    fwrite(image_buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char data[encInfo->size_secret_file];
    fread(data, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    if(encode_string_to_image(data, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch, 1, 1, fptr_src) > 0)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}
Status close_files(EncodeInfo *encInfo)
{
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    //Checking if the files can be opened or not
    if(open_files(encInfo)== e_failure)
    {
        return e_failure;
    }
    //Now all files are opened successfully , so are checking the capacity to see if the secret file can be encoded into the source image or not
    if(check_capacity(encInfo)== e_failure)
    {
        close_files(encInfo);
        return e_failure;
    }
    rewind(encInfo->fptr_src_image);
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    if(encode_size_MS(strlen(encInfo->MAGIC_STRING), encInfo) == e_failure)
    {
        return e_failure;
    }
    if(encode_magic_string(encInfo->MAGIC_STRING, encInfo) == e_failure)
    {
        return e_failure;
    }
    if(encode_size_extn(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        return e_failure;
    }
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
    {
        return e_failure;
    }
    if(encode_size_secret_data(encInfo->size_secret_file, encInfo) == e_failure)
    {
        return e_failure;
    }
    if(encode_secret_file_data(encInfo) == e_failure)
    {
        return e_failure;
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }
    close_files(encInfo);
    return e_success;
}
