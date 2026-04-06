#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

uint get_image_size_for_bmp(FILE *fptr_image) {
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);
    fread(&width,  sizeof(int), 1, fptr_image);
    fread(&height, sizeof(int), 1, fptr_image);
    printf("Width = %u, Height = %u\n", width, height);
    return width * height * 3;
}

uint get_file_size(FILE *fptr) {
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

Status open_files(EncodeInfo *encInfo) {
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (!encInfo->fptr_src_image) {
        fprintf(stderr, "ERROR: Cannot open %s\n", encInfo->src_image_fname);
        return e_failure;
    }
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (!encInfo->fptr_secret) {
        fprintf(stderr, "ERROR: Cannot open %s\n", encInfo->secret_fname);
        return e_failure;
    }
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (!encInfo->fptr_stego_image) {
        fprintf(stderr, "ERROR: Cannot open %s\n", encInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo) {
    if (argv[2] && strstr(argv[2], ".bmp"))
        encInfo->src_image_fname = argv[2];
    else return e_failure;

    if (argv[3])
        encInfo->secret_fname = argv[3];
    else return e_failure;

    encInfo->stego_image_fname = argv[4] ? argv[4] : "stego_image.bmp";
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo) {
    encInfo->image_capacity   = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if (encInfo->image_capacity > ((54 + 2 + 4 + 4 + 4 + encInfo->size_secret_file) * 8))
        return e_success;
    return e_failure;
}

Status copy_bmp_header(FILE *fptr_src, FILE *fptr_dest) {
    char header[54];
    fseek(fptr_src, 0, SEEK_SET);
    fread(header,  sizeof(char), 54, fptr_src);
    fwrite(header, sizeof(char), 54, fptr_dest);
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer) {
    unsigned int mask = 1 << 7;
    for (int i = 0; i < 8; i++) {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data & mask) >> (7 - i));
        mask >>= 1;
    }
    return e_success;
}

Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo) {
    for (int i = 0; i < size; i++) {
        fread(encInfo->image_data,  sizeof(char), 8, encInfo->fptr_src_image);
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, sizeof(char), 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo) {
    return encode_data_to_image(magic_string, strlen(magic_string), encInfo);
}

Status encode_size_to_lsb(char *buffer, int size) {
    unsigned int mask = 1 << 31;
    for (int i = 0; i < 32; i++) {
        buffer[i] = (buffer[i] & 0xFE) | ((size & mask) >> (31 - i));
        mask >>= 1;
    }
    return e_success;
}

Status encode_size(int size, FILE *fptr_src, FILE *fptr_stego) {
    char buffer[32];
    fread(buffer,  sizeof(char), 32, fptr_src);
    encode_size_to_lsb(buffer, size);
    fwrite(buffer, sizeof(char), 32, fptr_stego);
    return e_success;
}

Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo) {
    file_extn = ".txt";
    return encode_data_to_image(file_extn, strlen(file_extn), encInfo);
}

Status encode_secret_file_size(long int file_size, EncodeInfo *encInfo) {
    char buffer[32];
    fread(buffer,  sizeof(char), 32, encInfo->fptr_src_image);
    encode_size_to_lsb(buffer, (int)file_size);
    fwrite(buffer, sizeof(char), 32, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo) {
    char ch;
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    for (int i = 0; i < encInfo->size_secret_file; i++) {
        fread(encInfo->image_data,  sizeof(char), 8, encInfo->fptr_src_image);
        fread(&ch, sizeof(char), 1, encInfo->fptr_secret);
        encode_byte_to_lsb(ch, encInfo->image_data);
        fwrite(encInfo->image_data, sizeof(char), 8, encInfo->fptr_stego_image);
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest) {
    char ch;
    while (fread(&ch, 1, 1, fptr_src) > 0)
        fwrite(&ch, 1, 1, fptr_dest);
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo) {
    if (open_files(encInfo) != e_success)          { printf("Failed to open files\n");           return e_failure; }
    printf("Files opened successfully\n");

    if (check_capacity(encInfo) != e_success)      { printf("Image too small!\n");               return e_failure; }
    printf("Capacity check passed\n");

    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
                                                   { printf("Header copy failed\n");             return e_failure; }
    printf("Header copied\n");

    if (encode_magic_string(MAGIC_STRING_EN, encInfo) != e_success)
                                                   { printf("Magic string failed\n");            return e_failure; }
    printf("Magic string encoded\n");

    if (encode_size(4, encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
                                                   { printf("Ext size encode failed\n");         return e_failure; }
    printf("Extension size encoded\n");

    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
                                                   { printf("Extension encode failed\n");        return e_failure; }
    printf("Extension encoded\n");

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
                                                   { printf("File size encode failed\n");        return e_failure; }
    printf("File size encoded\n");

    if (encode_secret_file_data(encInfo) != e_success)
                                                   { printf("Secret data encode failed\n");      return e_failure; }
    printf("Secret data encoded\n");

    copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image);
    printf("✅ Encoding complete! Output: %s\n", encInfo->stego_image_fname);
    return e_success;
}