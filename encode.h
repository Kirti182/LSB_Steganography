#ifndef ENCODE_H
#define ENCODE_H

#include "types.h"
#include <stdio.h>

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE  (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX     100

typedef struct _EncodeInfo {
    char *src_image_fname;
    FILE *fptr_src_image;
    uint image_capacity;
    char image_data[MAX_IMAGE_BUF_SIZE];

    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    long int size_secret_file;

    char *stego_image_fname;
    FILE *fptr_stego_image;
} EncodeInfo;

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);
Status do_encoding(EncodeInfo *encInfo);
Status open_files(EncodeInfo *encInfo);
Status check_capacity(EncodeInfo *encInfo);
uint   get_image_size_for_bmp(FILE *fptr_image);
uint   get_file_size(FILE *fptr);
Status copy_bmp_header(FILE *fptr_src, FILE *fptr_dest);
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo);
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo);
Status encode_byte_to_lsb(char data, char *image_buffer);
Status encode_size(int size, FILE *fptr_src, FILE *fptr_stego);
Status encode_size_to_lsb(char *buffer, int size);
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo);
Status encode_secret_file_size(long int file_size, EncodeInfo *encInfo);
Status encode_secret_file_data(EncodeInfo *encInfo);
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest);

#endif