/*
FILE NAME: decode.c
Description: This file contains the complete implementation of the decoding process,
where the hidden extension, file size, and secret data are extracted from
the stego image using the LSB technique.
*/


#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "decode.h"
#include "types.h"
#include"common.h"

/*Read and validate decode arguments function*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //argv[2] -> .bmp -> store argv[2] in structure encInfo->src_image_fname = argv[2];
    if(argv[2] != NULL)
    {
        if(strstr(argv[2], ".bmp"))
        {
            decInfo -> stego_image_fname = argv[2];
        } 
        else
        {
            printf("Error: The stego image should be .bmp\n");
            return e_failure;
        }  
    }
    else
    {
        printf("Error: Stego image is not provided\n");
        return e_failure;
    }   
    
    if (argv[3] != NULL)
    {
        strcpy(decInfo->output_fname, argv[3]);
    }
    else
    {
        strcpy(decInfo->output_fname, "decoded");
    }

    return e_success;
}
   

/*open files*/
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "Error: Failed to open file %s\n", decInfo->stego_image_fname);

        return e_failure;
    }

    return e_success;
}


/* Skip BMP header (54 bytes) Function*/
Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET);
    return e_success;
}

/* Decode the byte from LSB Function*/
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;

    for(int i = 0; i < 8; i++)
    {
        char bit = image_buffer[i] & 1;
        *data |= (bit << i);
    }

    return e_success;
}

/*Decodes the string from LSB 0r Image Function*/
Status decode_string_from_lsb(char *data, int size, FILE *fptr_stego)
{
    char buffer[8];

    for(int i = 0; i < size; i++)
    {
        fread(buffer, 8, 1, fptr_stego);
        decode_byte_from_lsb(&data[i], buffer);
    }

    data[size] = '\0';

    return e_success;
}

/*Decodes the Integer From LSB Function*/
Status decode_integer_from_lsb(int *data, FILE *fptr_stego)
{
    char buffer[32];
    *data = 0;
    fread(buffer, 32, 1, fptr_stego);
    for (int i = 0; i < 32; i++)
    {
        int bit = buffer[i] & 1;
        *data = *data | (bit << i);
    }
    return e_success;
}

/*Decode the magic string Function*/
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[strlen(MAGIC_STRING)+1];
    if(decode_string_from_lsb(magic, strlen(MAGIC_STRING), decInfo -> fptr_stego_image) == e_failure)
    {
        printf("Error : Failed to decode magic string\n");
        return e_failure;
    }
    if(strcmp(magic, MAGIC_STRING) != 0)
    {
        return e_failure;
    }
    printf("SUCCESS: Magic String Verified\n");
    return e_success;
}

/* Decode the secret file size and file extension Function*/
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    int extn_size;

    decode_integer_from_lsb(&extn_size, decInfo->fptr_stego_image);

    decode_string_from_lsb(decInfo->extn_secret_file, extn_size, decInfo->fptr_stego_image);

    printf("SUCCESS: Extension decoded: %s\n", decInfo->extn_secret_file);

    /* Create output file now */
    char filename[50];
    strcpy(filename, decInfo->output_fname);
    strcat(filename, decInfo->extn_secret_file);

    decInfo->fptr_output = fopen(filename, "wb");

    if (decInfo->fptr_output == NULL)
      return e_failure;

    return e_success;
}

/*Decode the secret file size Function*/
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    decode_integer_from_lsb(&decInfo->size_secret_file, decInfo->fptr_stego_image);
    return e_success;
}

/*Decode secret file data Function*/
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image);
        decode_byte_from_lsb(&ch, buffer);
        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }
    return e_success;
}

/* Decoding Function*/
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_failure)
    {
        printf("ERROR: Failed to open files\n");
        return e_failure;
    }
    printf("SUCCESS: Files opened successfully\n");

    if(skip_bmp_header(decInfo -> fptr_stego_image) == e_failure)
    {
        printf("ERROR: Failed to Skip Header\n");
        return e_failure;
    }
    printf("SUCCESS: Skiped the Header successfully\n");

    if(decode_magic_string(decInfo) == e_failure)
    {
        printf("ERROR: Failed to Decode the magic string\n");
        return e_failure;
    }
    printf("SUCCESS: Decoded Magic String successfully\n");

    if(decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("ERROR: Failed to Decode Extn file string\n");
        return e_failure;
    }
    printf("SUCCESS: Decoded Extn successfully\n");

    if(decode_secret_file_size(decInfo) == e_failure)
    {
        printf("ERROR: Failed to Decode Extn file string\n");
        return e_failure;
    }
    printf("SUCCESS: Decoded Extn successfully\n");

    if(decode_secret_file_data(decInfo) == e_failure)
    {
        printf("ERROR: Failed to Decode Extn file string\n");
        return e_failure;
    }
    printf("SUCCESS: Decoded Secret Data successfully\n");

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}




