#ifndef DECODE_H
#define DECODE_H

#include "types.h"
#include <stdio.h>

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE  (MAX_SECRET_BUF_SIZE * 8)

typedef struct _DecodeInfo {
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE *fptr_output;

    char extn_output_file[100];
    long int size_output_file;

    char image_data[MAX_IMAGE_BUF_SIZE];
} DecodeInfo;

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
char   decode_byte_from_lsb(char *image_buffer);
Status decode_data_from_image(int size, FILE *fptr, char *buffer);
Status decode_size_from_image(FILE *fptr, int *size);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif