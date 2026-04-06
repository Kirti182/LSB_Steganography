#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status open_decode_files(DecodeInfo *decInfo) {
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (!decInfo->fptr_stego_image) {
        fprintf(stderr, "ERROR: Cannot open %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo) {
    if (argv[2] && strstr(argv[2], ".bmp"))
        decInfo->stego_image_fname = argv[2];
    else return e_failure;

    decInfo->output_fname = argv[3] ? argv[3] : "Output.txt";
    return e_success;
}

char decode_byte_from_lsb(char *image_buffer) {
    char data = 0;
    for (int i = 0; i < 8; i++)
        data = (data << 1) | (image_buffer[i] & 1);
    return data;
}

Status decode_data_from_image(int size, FILE *fptr, char *buffer) {
    char image_buf[8];
    for (int i = 0; i < size; i++) {
        fread(image_buf, sizeof(char), 8, fptr);
        buffer[i] = decode_byte_from_lsb(image_buf);
    }
    return e_success;
}

Status decode_size_from_image(FILE *fptr, int *size) {
    char image_buf[8];
    *size = 0;
    for (int i = 0; i < 32; i++) {
        fread(image_buf, sizeof(char), 1, fptr);
        *size = (*size << 1) | (image_buf[0] & 1);
    }
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo) {
    int len = strlen(MAGIC_STRING_EN);
    char decoded[10] = {0};
    decode_data_from_image(len, decInfo->fptr_stego_image, decoded);
    if (strncmp(decoded, MAGIC_STRING_EN, len) == 0) {
        printf("Magic string matched ✅\n");
        return e_success;
    }
    printf("Magic string mismatch ❌\n");
    return e_failure;
}

Status decode_secret_file_extn(DecodeInfo *decInfo) {
    int ext_len = 0;
    decode_size_from_image(decInfo->fptr_stego_image, &ext_len);
    decode_data_from_image(ext_len, decInfo->fptr_stego_image, decInfo->extn_output_file);
    decInfo->extn_output_file[ext_len] = '\0';
    printf("Decoded extension: %s\n", decInfo->extn_output_file);
    return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo) {
    int size = 0;
    decode_size_from_image(decInfo->fptr_stego_image, &size);
    decInfo->size_output_file = size;
    printf("Decoded file size: %ld bytes\n", decInfo->size_output_file);
    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo) {
    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (!decInfo->fptr_output) {
        fprintf(stderr, "ERROR: Cannot create output file\n");
        return e_failure;
    }
    char ch;
    for (int i = 0; i < decInfo->size_output_file; i++) {
        decode_data_from_image(1, decInfo->fptr_stego_image, &ch);
        fwrite(&ch, sizeof(char), 1, decInfo->fptr_output);
    }
    fclose(decInfo->fptr_output);
    printf("✅ Decoding complete! Output: %s\n", decInfo->output_fname);
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo) {
    if (open_decode_files(decInfo) != e_success) return e_failure;
    printf("Stego image opened\n");

    // Skip 54-byte BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    if (decode_magic_string(decInfo) != e_success) return e_failure;
    if (decode_secret_file_extn(decInfo) != e_success) return e_failure;
    if (decode_secret_file_size(decInfo) != e_success) return e_failure;
    if (decode_secret_file_data(decInfo) != e_success) return e_failure;

    return e_success;
}