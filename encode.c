/*
File name : encode.c
Description : This file contains the complete implementation of the encoding process,
where the secret file’s extension, size, and data are hidden inside a
BMP image using the LSB technique.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
* Input: Image file ptr
* Output: width * height * bytes per pixel (3 in our case)
* Description: In BMP Image, width is stored in offset 18,
* and height after that. size is 4 bytes
*/

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //argv[2] -> .bmp -> store argv[2] in structure encInfo->src_image_fname = argv[2];
    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Source image must be .bmp file\n");
        return e_failure;
    }

    // argv[3] -> .txt -> encInfo->secret_fname = argv[3] -> strcpy(encInfo->extn_secret_file, strstr(argv[3], "."))
    if (strstr(argv[3], ".") != NULL)
    {
        encInfo->secret_fname = argv[3];

        /* Store extension of secret file */
        strncpy(encInfo->extn_secret_file, strstr(argv[3], "."), MAX_FILE_SUFFIX - 1);

        encInfo->extn_secret_file[MAX_FILE_SUFFIX - 1] = '\0';
    }
    else
    {
        printf("ERROR: Secret file must have extension\n");
        return e_failure;
    }

    // argv[4] -> NULL-> store "stego.bmp" in structure
    if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("ERROR: Output file must be .bmp\n");
            return e_failure;
        }
    }
    //-> no NULL -> .bmp -> store argv[4] in structure  
    else
    {
        /* Default output file */
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/*
* Get File pointers for i/p and o/p files
* Inputs: Src Image file, Secret file and
* Stego Image file
* Output: FILE pointer for above files
* Return Value: e_success or e_failure, on file errors
*/

Status open_files(EncodeInfo *encInfo)
{
    /* Open Source Image file */
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);
        return e_failure;
    }

    /* Open Secret file */
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");

    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    /* Open Stego Image file */
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                encInfo->stego_image_fname);
        return e_failure;
    }

    /* If all files opened successfully */
    return e_success;
}

/* Chech Capacity Function */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    uint required_size = (strlen(MAGIC_STRING) + 4 + strlen(encInfo->extn_secret_file) + 4 + encInfo->size_secret_file) * 8;

    uint available_size = encInfo->image_capacity - 54;

    if (available_size >= required_size)
    {
        return e_success;
    }
    else
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

/*Copy bmp header function*/
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);
  
    char arr[54];

    fread(arr, 54, 1, fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);

    return e_success;
}

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        /* Clear LSB of image byte */
        image_buffer[i] = image_buffer[i] & (~1);
        /* Set LSB with data bit */
        char get = (data & (1 << i)) >> i;
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success;
}

/*Encode Integer to LSB Function*/
Status encode_integer_to_lsb(int data, char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        image_buffer[i] = image_buffer[i] & (~1);
        char get = (data & (1 << i)) >> i;
        image_buffer[i] = image_buffer[i] | get;
    }
    return e_success; 
}

/*Encode String to LSB or Image Function*/
Status encode_string_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char arr[8];
    for(int i = 0; i < size; i++)
    {
        fread(arr, 8, 1, fptr_src_image);
        encode_byte_to_lsb(data[i], arr);
        fwrite(arr, 8, 1, fptr_stego_image);
    }
    return e_success;
}

/*Encode Magic String Function*/
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    encode_string_to_image(magic_string, strlen(MAGIC_STRING), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    return e_success;
}

/*Encode Secret Extension Size*/
Status encode_secret_extn_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 32, 1, encInfo -> fptr_src_image);
    encode_integer_to_lsb((int)file_size, arr);
    fwrite(arr, 32, 1, encInfo -> fptr_stego_image);

    return e_success;
}

/*Encode Secret File Extension Size*/
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    encode_string_to_image(file_extn, strlen(file_extn), encInfo -> fptr_src_image, encInfo -> fptr_stego_image);
    return e_success;
}

/*Encode Secret File Size Function*/
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];
    fread(arr, 32, 1, encInfo -> fptr_src_image);
    encode_integer_to_lsb(file_size, arr);
    fwrite(arr, 32, 1, encInfo -> fptr_stego_image);

    return e_success;
}

/*Encode Secret File Data Function*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[8];

    rewind(encInfo->fptr_secret);

    for(int i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(&ch, 1, 1, encInfo->fptr_secret);
        fread(buffer, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(ch, buffer);
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
    }    

    return e_success;
}

/*Copy of remaining image data Function*/
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) > 0)
    {
        fwrite(&ch, 1, 1, fptr_dest);
    }
    return e_success;
}


/*Encoding Function*/
Status do_encoding(EncodeInfo *encInfo)
{
    // open_files() == e_failure -> error -> return e_failure, Otherwise print success message
    if(open_files(encInfo) == e_failure)
    {
        printf("ERROR: Failed to open files\n");
        return e_failure;
    }
    printf("SUCCESS: Files opened successfully\n");

    //check_capacity() == e_failure -> error -> return e_failure, Otherwise print success message
    if(check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Insufficient image capacity\n");
        return e_failure;
    }
    printf("SUCCESS: Image has enough capacity\n");
 
    //copy_bmp_header() == e_failure -> error -> return e_failure, Otherwise print success message
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy BMP header\n");
        return e_failure;
    }
    printf("SUCCESS: BMP header copied\n");
 
    //encode_magic_string() == e_failure -> error -> return e_failure, Otherwise print success message
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("ERROR: Magic string encoding failed\n");
        return e_failure;
    }
    printf("SUCCESS: Magic string encoded\n");

    if(encode_secret_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("ERROR: Extension size encoding failed\n");
        return e_failure;
    }
    printf("SUCCESS: Secret file extension encoded\n");

    if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_failure)
    {
        printf("ERROR: Extension encoding failed\n");
        return e_failure;
    }
    printf("SUCCESS: Secret file extension encoded\n");

    if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) == e_failure)
    {
        printf("ERROR: Secret file size encoding failed\n");
        return e_failure;
    }
    printf("SUCCESS: Secret file data encoded\n");

    if(encode_secret_file_data(encInfo) == e_failure)
    {
        printf("ERROR: Secret file data encoding failed\n");
        return e_failure;
    }
    printf("SUCCESS: Secret file data encoded\n");

    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to copy remaining image data\n");
        return e_failure;
    }
    printf("SUCCESS: Remaining image data copied\n");

    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    return e_success;
}