#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include"common.h"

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

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(argv[2]==NULL)// Check if input image file is given
    {
        printf("ERROR: ");
        return e_failure;
    }

    char *ptr;
    ptr=strchr(argv[2],'.');
    if(ptr!=NULL)
    {
        if(strcmp(ptr,".bmp")==0)//Check input image is .bmp file
        {
            encInfo->src_image_fname = argv[2];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }

    if(argv[3]!=NULL)
    {
       FILE *fp = fopen(argv[3], "r");
        
        if(fp!=NULL)
        {
            encInfo->secret_fname = argv[3];
            fclose(fp);
            char *ptr3;
            ptr3=strchr(argv[3],'.');
            strcpy(encInfo->extn_secret_file,ptr3);
        }
        else
        {
            return e_failure;
        }
    }
    else
    return e_failure;
   
    char *ptr2;
    
    if(argv[4]!=NULL)
    {
        ptr2=strchr(argv[4],'.');
        if(ptr2!=NULL && strcmp(ptr2,".bmp")==0)
        {
            encInfo->stego_image_fname=argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname="secret_image.bmp";
    }
    return e_success;  
}
// This function controls the encoding process
Status do_encoding(EncodeInfo *encInfo)
{
   Status ret = open_files(encInfo);//This function is to open files
   if(ret==e_success)
   {
        printf("Open file is done\n");
        printf("## Encoding Procedure Started ##\n");
        Status ret = check_capacity(encInfo);//Check if image has enough space to hide data
        if(ret==e_success)
        {
            
            printf("Check capacity is done\n");
            fseek(encInfo->fptr_src_image,0,SEEK_SET);
            //Copy first 54 bytes (header) of BMP image
            Status ret = copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image);
            if(ret==e_success)
            {
                printf("copied bmp header\n");
                Status ret=encode_byte_to_lsb(encInfo->secret_data[0],encInfo->image_data);
                if(ret==e_success)
                {
                    printf("Encoded bytes are successful\n");
                    Status ret=encode_magic_string(MAGIC_STRING,encInfo);//Encode magic string
                    if(ret==e_success)
                    {
                        printf("encoded magic string was successful\n");
                        Status ret=encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo);//Encode secret file extention size
                        if(ret==e_success)
                        {
                            printf("secret file extn size was encoded\n");
                            Status ret=encode_secret_file_extn(encInfo->extn_secret_file,encInfo);//Encode secret file extention
                            if(ret==e_success)
                            {
                                printf("secret file extn is encoded\n");
                                Status ret=encode_secret_file_size(encInfo->size_secret_file,encInfo);//Encode secret file size
                                if(ret==e_success)
                                {
                                    printf("secret file size is encoded\n");
                                    Status ret=encode_secret_file_data(encInfo);//Encode secret file data
                                    if(ret==e_success)
                                    {
                                        printf("secret file data is encoded\n");
                                        Status ret=copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image);//Copy remaining left over data
                                        if(ret==e_success)
                                        {
                                            printf("Encoded was done successfully\n");
                                        }
                                        else
                                        {
                                            printf("Failed to copy remaining image data\n");
                                        }
                                    }
                                    else
                                    {
                                        printf("Failed to encode secret file data\n");
                                    }
                                }
                                else
                                {
                                    printf("Failed to encode secret file size\n");
                                }
                            }
                            else
                            {
                                printf("Faile to encode secret file extn\n");
                            }


                        }
                        else
                        {
                            printf("Failed to encode secret file extn size\n");
                        }
                    }
                    else
                    {
                        printf("Failed to encode magic string\n");
                    }
                }
                else
                {
                    printf("Failed to encode bytes\n");
                }
            }
            else 
            {
                printf("Failed to copy BMP header\n");
            }
        }
        else
        {
            printf("Failed to check Capacity\n");
        } 
    }
    else
    {
        printf("Failed to open file\n");
    }
   
}
/* This function checks if image can store secret data */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
    // Check if image has sufficient space
    long total=(strlen(MAGIC_STRING)*8)+32+strlen(encInfo->extn_secret_file)*8+32+(encInfo->size_secret_file)*8;
    if(encInfo->image_capacity>total)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }

}
uint get_file_size(FILE *fptr)
{
    long size;
    //fptr=fopen(encInfo->fptr_secret,"r")
    fseek(fptr,0,SEEK_END);
    size=ftell(fptr);
    //printf("File size is %lb",size);
    fseek(fptr,0,SEEK_SET);
    return size;
}
//This function copies first 54 bytes of BMP image
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    fread(buffer,1,54,fptr_src_image);
    fwrite(buffer,1,54,fptr_dest_image);
    return e_success;
}
//This function hides data into image using LSB method
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
        char bit=(data>>(i))&1;
        image_buffer[i]=image_buffer[i]&~1;
        image_buffer[i]=image_buffer[i] | bit;
    }
    return e_success;
}
// This function encodes magic string into the image
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    for(i=0;i<strlen(magic_string);i++)
    {
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }
    return e_success;
}
// This function encodes secret file size into image
Status encode_secret_file_extn_size(long extn_size, EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    char *ptr=(char*)&extn_size;
    for(i=0;i<4;i++)
    {
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ptr[i],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);

    }
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    for(i=0;i<strlen(file_extn);i++)
    {
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }
    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    char *ptr=(char*)&file_size;
    for(i=0;i<4;i++)
    {
        fread(buffer,1,8,encInfo->fptr_src_image);
        encode_byte_to_lsb(ptr[i],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);

    }
    return e_success;
}
//This function encodes secret file data into image
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    while(!feof(encInfo->fptr_secret))
    {
        fread(buffer,1,8,encInfo->fptr_src_image);
        fread(encInfo->secret_data,1,1,encInfo->fptr_secret);
        encode_byte_to_lsb(encInfo->secret_data[0],buffer);
        fwrite(buffer,1,8,encInfo->fptr_stego_image);
    }
    return e_success;
}
//This function copies remaining image data
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[8];
    while(fread(&buffer,1,1,fptr_src)>0)
    {
        
        fwrite(&buffer,1,1,fptr_dest);
    }
    return e_success;

}
