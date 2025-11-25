/*
NAME = SANDEEP HOSMANI
DATE = 17/11/25
DESCRIPTION: ****** LSB IMAGE STEGANOGRAPHY ******

     -> The project hides secret data inside a BMP image using the Least Significant Bit (LSB) technique.
     -> The program embeds file contents (text, source code, etc.) into selected pixel bytes of a .bmp image without visibly altering the image.
     -> The project supports two operations — encoding (-e) and decoding (-d).
     -> Encoding embeds a secret file into a BMP image.
     -> Decoding extracts the previously hidden file from a stego BMP image.

*/

#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"

int main(int argc,char* argv[]) 
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    if(argc > 1)
    {
    	if(check_operation_type(argv) == e_encode) // checking the operation 
    	{
		if(argc >= 4 && argc <= 5)
	    	{
                	if(read_and_validate_encode_args(argv,&encInfo) == e_success) // read validate the arguments
			{
				printf("\n");
                     		if(do_encoding(&encInfo)==e_success) // start encoding
				{
					printf("ENCODING IS DONE 👍\n");
					printf("\n");
					printf("********************************* ENCODING COMPLETED *********************************\n\n");
					fclose(encInfo.fptr_src_image); // closing the files 
                                        fclose(encInfo.fptr_secret);
                                        fclose(encInfo.fptr_stego_image);
				}
			}
	    	}
	    	else
	    	{
		    	printf("Error : Insuffisience arguments\n"); // printing the error massage if arguments are not passed
			usage();
   	    	}
        }
	else if(check_operation_type(argv) == e_decode) // checking the operation
	{
                if(argc >=3 && argc <= 4)
	        {
                         if(read_and_validate_decode_args(argv,&decInfo) == e_success) // read and validate the argumets
		         {
			         if(do_decoding(&decInfo) == e_success) // start decodeing
			         {
                                        printf("SECRET DATA IS DECODED 👍 \n");
					printf("\n********************************* DECODING COMPLETED *********************************\n\n");
			         }
                         
		         }
	      }
	      else
	      {
		      printf("Error : Insufficient arguments\n");
		      usage();
	      }
	}
	else
	{
		printf("Error : Encoding and Decoding arguments are messing:\n");
		usage();
	}
    }
    else
    {
	    printf("Error : NO argument is passed :\n ");
	    usage();
    }
    
    

    return 0;
}

// Help for usage
void usage()
{
	printf("Error: Unsupported operation types!!!\n");
	printf("Usage:\n");
	printf("1. Encoding -> ./a.out -e <source.bmp file> <secret_file> <optional - output.bmp file>\n");
	printf("1. Decoding -> ./a.out -d <source.bmp file> <optional - output.txt file>\n");

}

