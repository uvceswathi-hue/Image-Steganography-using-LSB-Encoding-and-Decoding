/*
PROJECT NAME: Steganography Image using LSB 
FILE NAME: main.c
LANGUAGE: C
Description: This program performs image steganography using the LSB (Least Significant Bit) method. 
             It allows users to hide or extract secret data from an image.

Operations supported:
-e → Encoding (hide secret data inside image)
-d → Decoding (retrieve hidden data from image)

Submission Date: 26-02-2026
*/


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

/* Check operation type */
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}

int main(int argc, char *argv[])
{

    //res = check_operationType(argv);

    //res -> e_encode -> read_and_validate_encodde_arg(); -> do_encoding();

    //res -> e_decode -> read_and_validate_decode_arg(); -> do_decoding();

    //res -> e_usupported -> error -> terminate

    if (argc <= 2)
    {
        printf("ERROR: Invalid arguments\n");
        return 1;
    }

    OperationType op = check_operation_type(argv);
    DecodeInfo decInfo;
    EncodeInfo encInfo;

    if (op == e_encode)
    {
        printf("INFO: Encoding selected\n");

        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("ERROR: Argument validation failed\n");
            return 1;
        }

        if (do_encoding(&encInfo) == e_success)
        {
            printf("SUCCESS: Encoding completed!\n");
        }
        else
        {
            printf("ERROR: Encoding failed\n");
        }
    }
    else if (op == e_decode)
    {
        printf("INFO: Decoding selected\n");

        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("ERROR: Argument validation failed\n");
            return 1;
        }

        if (do_decoding(&decInfo) == e_success)
        {
            printf("SUCCESS: Decoding completed!\n");
        }
        else
        {
            printf("ERROR: Decoding failed\n");
        }
    }
    else
    {
        printf("ERROR: Unsupported operation\n");
    }

    return 0;
}
