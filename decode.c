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


#include<stdio.h>
#include "types.h"
#include<string.h>
#include "common.h"
#include "decode.h"

// read and validate the arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
	char* ptr = strstr(argv[2],".");
	if(strcmp(ptr,".bmp") == 0)
	{
		decInfo->stego_image_fname_decode = argv[2];
		if(argv[3]!=NULL)
		{
			
			 strcpy(decInfo->secret_decode,argv[3]);
			 return e_success;
		}
		else
		{
			strcpy(decInfo->secret_decode,"data");
			return e_success;
		}
	}
	else
	{
		printf("extension is .bmp file\n");
		return e_failure;
	}
}

// start decoding
Status do_decoding(DecodeInfo *decInfo)
{
        printf("\n********************************* DECODING STARTED ***********************************\n\n");
	if(open_image_files(decInfo) == e_success)
	{
	    printf("INFO: The image is file is opened successfully!!!\n");
            if(skip_bmp_header(decInfo) == e_success)
	    {
		printf("INFO: Decoding of magic string size is done successfully!!!\n");
                if(decode_magic_string(decInfo) == e_success)
		{
			printf("INFO: Decoding of magic string is done successfully!!!\n");
			if(decode_secret_file_extn_size(decInfo) == e_success)
			{
			    printf("INFO: Decoding of size of secret file extension is done successfully!!!\n");
                            if(decode_secret_file_extn(decInfo) == e_success)
			    {
				printf("INFO: Decoding of secret file extension is done successfully!!!\n");
                                if(decode_secret_code_size(decInfo) == e_success)
				{
				     printf("INFO: Decoding of secret file size is done successfully!!!\n");
                                     if(decode_secret_code_data(decInfo) == e_success)
				     {
					     printf("INFO: Decoding of secret file data is done successfully!!!\n");

					     return e_success;
				     }
				     else
				     {
					     return e_failure;

				     }
				}
				else
				{
					printf("Error: unable to decode code size\n");
					return e_failure;

				}
			    }
			    else
			    {
				    printf("Error: unable to decode the extension\n");
				    return e_failure;

			    }
			}
			else
			{
				printf("Error: unable to decode the extension size\n");
				return e_failure;
			}

		}
		else
		{
                          printf("Error: file does not content magic string\n");
			  return e_failure;
		}

	    }
	    else
	    {
                    printf("Error: header not skipped \n");
		    return e_failure;
	    }
	}
	else
	{
             printf("Error: file not found:\n");
	     return e_failure;
	}

}
// opening the files
Status open_image_files(DecodeInfo *decInfo)
{
      decInfo->sptr_stego_image_decode = fopen(decInfo->stego_image_fname_decode, "r");
      if (decInfo->sptr_stego_image_decode == NULL)
    	{
        	perror("fopen");
        	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname_decode);

        	return e_failure;
    	}
        return e_success;
}

// skip the bmp header
Status skip_bmp_header(DecodeInfo *decInfo)
{
	fseek(decInfo->sptr_stego_image_decode,54,SEEK_SET);
	return e_success;
}

// decode magic string
Status decode_magic_string(DecodeInfo *decInfo)
{
	int i;
	char magic[3];
	for(i = 0;i < 2;i++)
	{
	    char buffer[8];
	    fread(buffer,8,1,decInfo->sptr_stego_image_decode);
	    magic[i] = decode_byte_to_lsb(buffer);
	}
	magic[i] = '\0';
	if(strcmp(magic,"#*") == 0)
	{
		return e_success;
	}
	else
	{
		return e_failure;
	}


}

// decode byte to lsb
char decode_byte_to_lsb(char *image_buffer)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | (image_buffer[i] & 1) << i;
    }
    return ch;
}

// decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
         char extn_buffer[32];
	 fread(extn_buffer,32,1,decInfo->sptr_stego_image_decode);
	 decInfo->extn_size = decode_int_from_lsb(extn_buffer);
//	 printf("size of ext = %d\n",decInfo->extn_size);
//	 int pos2 = ftell(decInfo->sptr_stego_image_decode);
//       printf("pos2 = %d\n",pos2);
	 return e_success;

}

// decode int from lsb
int decode_int_from_lsb(char* extn_buffer)
{
        int num = 0;
	for(int i=0;i< 32;i++)
	{
		num = num | (extn_buffer[i] & 1) << i;
	}
	return num;
}

// decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
	int j;
	char extn_buff[decInfo->extn_size+1];
        for(j=0;j<decInfo->extn_size;j++)
	{
            char buffer[8];
            fread(buffer,8,1,decInfo->sptr_stego_image_decode);
	    extn_buff[j] = decode_byte_to_lsb(buffer);

	}
	extn_buff[j] = '\0';
	decInfo->secret_decode[sizeof(decInfo->secret_decode)] = '\0';
	strcat(decInfo->secret_decode,extn_buff);
	return e_success;


}

// decode secret code size
Status decode_secret_code_size(DecodeInfo *decInfo)
{     
    	 char extn_buffer[32];
         fread(extn_buffer,32,1,decInfo->sptr_stego_image_decode);
         decInfo->code_size = decode_int_from_lsb(extn_buffer);
//       printf("size of code = %d\n",decInfo->code_size);
//       int pos2 = ftell(decInfo->sptr_stego_image_decode);
//       printf("pos2 = %d\n",pos2);
         return e_success;
}

// decode secret code data 
Status decode_secret_code_data(DecodeInfo *decInfo)
{
	FILE* str = fopen(decInfo->secret_decode,"w");
	if(str == NULL)
	{
		printf("file can not be open\n");
		return e_failure;
	}
	printf("INFO: The secret file is opened successfully!!!\n");
        for (int i = 0; i < decInfo->code_size; i++)
    	{
		
                char buffer[8];
        	fread(buffer, 8, 1, decInfo->sptr_stego_image_decode);

        	char ch = decode_byte_to_lsb(buffer); 
        	fputc(ch,str);
              	
    	}

    	fclose(str);
//	int pos3 = ftell(decInfo->sptr_stego_image_decode);
//        printf("pos3 = %d\n",pos3);
    	return e_success;


}
