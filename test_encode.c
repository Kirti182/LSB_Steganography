#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage:\n");
        printf("  Encode: ./lsb -e scenic.bmp secret.txt [output.bmp]\n");
        printf("  Decode: ./lsb -d stego_image.bmp [output.txt]\n");
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        EncodeInfo encInfo;
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
            do_encoding(&encInfo);
        else
            printf("Invalid encode arguments!\n");

    } else if (strcmp(argv[1], "-d") == 0) {
        DecodeInfo decInfo;
        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
            do_decoding(&decInfo);
        else
            printf("Invalid decode arguments!\n");

    } else {
        printf("Unknown flag: %s\n", argv[1]);
    }

    return 0;
}