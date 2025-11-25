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
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
// performing the operation based on the argument 
OperationType check_operation_type(char *argv[])
{

        if(!(strcmp(argv[1],"-e"))) // Encoding 
        {
                return e_encode;
        }
        else if(!(strcmp(argv[1],"-d")))  // decoding
        {
                return e_decode;
        }
        else
        {
                return e_unsupported; // 
        }
}
// validate the commond line arguments 
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{   
    
    char* ptr = strstr(argv[2],".bmp");               // getting the address of sub string
    if(ptr != NULL && strcmp(ptr,".bmp")==0)          // based on that we comparing the strings
    {
          encInfo->src_image_fname = argv[2];         // storing the sourc name in structure member
          char* str = strstr(argv[3],".");
          if(str != NULL && ((strcmp(str,".txt"))==0 || (strcmp(str,".c"))==0 || (strcmp(str,".sh"))==0))
          {
                  encInfo->secret_fname = argv[3];     // storing the secret file name in structure member
          }
          else
          {
                  printf("Error : Secret file should be .txt or .c or .sh  file :\n");
                  return e_failure;
          }


          if(argv[4]!=NULL)   // checking the 5 argument is passed or not
          {
                  char* ptrs = strstr(argv[4],".bmp");
                  if((strcmp(ptrs,".bmp"))==0)
                  {
                          encInfo->stego_image_fname = argv[4];
                          return e_success;
                  }
                  else
                  {
                          printf("Error : Output file should be '.bmp file' :\n ");
                          return e_failure;
                  }

          }
          else
          {
		  // default out file is stored in structure member
                  encInfo->stego_image_fname = "stego.bmp";
                  return e_success;
          }
    }
    else
    {
            printf("Error : 1st argument should be '.bmp file' :\n");
            return e_failure;
    }
}
Status do_encoding(EncodeInfo *encInfo)
{
	printf("\n## Encoding can be Started ##\n");
	if(open_files(encInfo) == e_success)
	{
                printf("INFO: All the files opened successfully!!\n");
		if(check_capacity(encInfo) == e_success)
      		{
                        printf("INFO: Checking of image file capacity is done!!!\n");
			printf("\n");
			printf("********************************* ENCODING STARTED ***********************************\n\n");
			if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
			{
			    printf("INFO: BMP header copied successfully!!!\n");
                            if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
			    {
				 printf("INFO: Encoding of magic string length is successfully!!!\n");
                                 if(encode_secret_file_size(strlen(encInfo->extn_secret_file),encInfo) == e_success)
				 {
				       printf("INFO: Secret file extension size encodede successfully!!!\n");
                                       if(encode_secret_file_extn(encInfo->extn_secret_file,strlen(encInfo->extn_secret_file),encInfo) == e_success)
				       {
					       printf("INFO: Secret file extension encoded successfully!!!\n");
					       if(encode_secret_file_size(encInfo->secreat_file_size,encInfo) == e_success)
					       {
						   printf("INFO: Secret file size encoded successfully!!!\n");
                                                   if(encode_secret_file_data(encInfo) == e_success)
						   {
							   printf("INFO: Secret file encoded successfully\n");
							  
							   if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
							   {
								   printf("INFO: Copying the rest of the data is successfully!!!\n");
                                                                   return e_success;
							   }
							   else
							   {
								   return e_failure;

							   }

						   }
						   else
						   { 
							   printf(" Error : Secret file data is not copied:----------------- :\n");
							   return e_failure;

						   }
					       }
					       else
					       {
						       printf("Error : the secret file size is not copied:-----------------\n");
						       return e_failure;
					       }


				       }
				       else
				       {
                                             printf("Error : The extension is not copied:-----------------\n");
					     return e_failure;
				       }

				 }
				 else
				 {
					 printf("Errot : the size of extension is not copied:-----------------\n");
					 return e_failure;

				 }

			    }
			    else
			    {
				    printf("Error : magic string is not copied:-----------------\n");
				    return e_failure;
			    } 
			}
			else
			{
				printf("Error : header is not copied:-----------------\n");
				return e_failure;

			}

       		}
		else
		{
			printf("Error : the file is not suitable for hide the data:-----------------\n");
			return e_failure;
		}
	}
	else
	{
		printf("Error : the file can't be open:-----------------\n");
		return e_failure;
	}


}
//  checking the capacity of file to store the secret data
Status check_capacity(EncodeInfo *encInfo)
{
	// getting the original image file size
	uint image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

	// finding the size of the magic string
	int magic_stringlen = strlen(MAGIC_STRING);

	// storing the extension in structure member base  on the argument  
        char* extr = strstr(encInfo->secret_fname,".");
	strcpy(encInfo->extn_secret_file,extr);

	// finding the length of extension
	int extension = strlen(encInfo->extn_secret_file);

	// getting the secret file size
	uint secreat_file_size = get_file_size(encInfo->fptr_secret);
	encInfo->secreat_file_size = secreat_file_size;
        
	// adding the all the above data and camparing with original image file size 
	uint Encoding_things = 54 + (magic_stringlen + extension + 4  + 4 + secreat_file_size)*8;
         
        if(Encoding_things < image_capacity)
	{
		return e_success;
	}
        else
	{
		return e_failure;
	}	

}
// getting the size of secret file
uint get_file_size(FILE *fptr)
{
      fseek(fptr,0,SEEK_END);
      uint pos = ftell(fptr);
      rewind(fptr);
      return pos;

}
// copy the header soure the destination file
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
       rewind(fptr_src_image);
       char buffer[54];
       fread(buffer,54,1,fptr_src_image);
       fwrite(buffer,54,1,fptr_dest_image);

       int pos = ftell(fptr_dest_image);
       printf("size = %d\n",pos);
       if(pos == 54)
       {
	       return e_success;
       }
       else
       {
	       return e_failure;
       }
}
// encoding the magic string 
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image(magic_string,strlen(magic_string),encInfo) == e_success)
    {
	    return e_success;
    }
    else
    {
	    return e_failure;
    }
}

// encode data to image
Status encode_data_to_image(char *data, int size,EncodeInfo *encInfo)
{
	for(int i=0;i<size;i++)
	{
		char image_buffer[8];
		fread(image_buffer,8,1,encInfo->fptr_src_image);
		encode_byte_to_lsb(data[i],image_buffer);
		fwrite(image_buffer,8,1,encInfo->fptr_stego_image);

	}

        int pos = ftell(encInfo->fptr_stego_image);
        printf("size = %d\n",pos);
	return e_success;

}

// encode the byte to lsp 
Status encode_byte_to_lsb(char data, char *image_buffer)
{
	for (int i = 0; i < 8; i++)
        {
              image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> i) & 1);
              

        }
	return e_success;


}

// encode the file size 
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
	char buffer[32];
	fread(buffer,32,1,encInfo->fptr_src_image);
	encode_int_to_lsb(file_size,buffer);
	fwrite(buffer,32,1,encInfo->fptr_stego_image);

        int pos = ftell(encInfo->fptr_stego_image);
        printf("size = %d\n",pos);
	return e_success;
}

// encode int to lsb
Status encode_int_to_lsb(int size,char* buffer)
{
    for(int i=0;i<32;i++)
    {
	    buffer[i] = (buffer[i] & 0xFE) | ((size >> i) & 1);
	    
    }
    return e_success;

}

// encode the secret file extension
Status encode_secret_file_extn(char *file_extn,int size,EncodeInfo *encInfo)
{
	for(int i=0;i<size;i++)
        {
                char image_buffer[8];
                fread(image_buffer,8,1,encInfo->fptr_src_image);
                encode_byte_to_lsb(file_extn[i],image_buffer);
                fwrite(image_buffer,8,1,encInfo->fptr_stego_image);

        }

        int pos = ftell(encInfo->fptr_stego_image);
        printf("size = %d\n",pos);
        return e_success;


}
// encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
        char buffer[8];
        int ch;
        while((ch = fgetc(encInfo->fptr_secret)) != EOF)
        {
	       
                fread(buffer, 8, 1, encInfo->fptr_src_image);
                encode_byte_to_lsb(ch, buffer);
                fwrite(buffer, 8, 1, encInfo->fptr_stego_image);
        }


        int pos = ftell(encInfo->fptr_stego_image);
        printf("size = %d\n",pos);
	return e_success;
}
// copy remainig image data to destination file
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
        int ch;
        while((ch = fgetc(fptr_src))!=EOF)
        {
                fputc(ch,fptr_dest);
        }
        return e_success;
}

