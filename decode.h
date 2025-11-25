#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
*/

typedef struct _DecodeInfo
{
  /* Secret File Info */
    char secret_decode[20];         //store the scret_frame
    FILE *sptr_secret;              //file poimter for secret_file
    int extn_size;                  // Extension size
    int code_size;                  // Code size

    /* Decoded Image Info */
    char *stego_image_fname_decode;  // decoding file name
    FILE *sptr_stego_image_decode;   // decoding file pointer 

} DecodeInfo;
/* Read and Validate the arguments for Decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo); 

/* Start Decoding operation */
Status do_decoding(DecodeInfo *decInfo);

/* Open the stego image file */
Status open_image_files(DecodeInfo *decInfo);

/* Skip BMP Header Bytes */
Status skip_bmp_header(DecodeInfo *decInfo);

/* Decode Magic String */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode Byte from LSb */
char decode_byte_to_lsb(char *image_buffer);

/* Decode Secret File Extension Size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Decode Int from LSB */
int decode_int_from_lsb(char* extn_buffer);

/* Decode Secret File Extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode Secret Code Size */
Status decode_secret_code_size(DecodeInfo *decInfo);

/* Decode Secret Code Data */
Status decode_secret_code_data(DecodeInfo *decInfo);

void usage();

#endif
