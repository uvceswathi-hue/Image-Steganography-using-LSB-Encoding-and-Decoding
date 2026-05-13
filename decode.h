#ifndef DECODE_H
#define DECODE_H
#define MAX_FILE_SUFFIX 10

#include "types.h"
#include"common.h"

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output File Info */
    char output_fname[20];
    FILE *fptr_output;

    char extn_secret_file[MAX_FILE_SUFFIX];
    int size_secret_file;

} DecodeInfo;

/* Decoding function prototype */

/* Read and validate decode args*/
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/*skip bmp header*/
Status skip_bmp_header(FILE *fptr_stego);

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo);

Status decode_integer_from_lsb(int *data, FILE *fptr_stego);

/* Decode extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode string from LSB */
Status decode_string_from_lsb(char *data, int size, FILE *fptr_stego);

/* Decode byte from LSB */
Status decode_byte_from_lsb(char *data, char *image_buffer);

#endif
