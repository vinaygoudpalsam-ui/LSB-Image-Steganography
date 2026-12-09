#include<stdio.h>
#include"decode.h"
#include"types.h"
#include<string.h>
#include "common.h"
//This function checks and validates decoding command line arguments
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo)
{
    if(argv[2]==NULL) // Check if input file is present or not
    {
        printf("ERROR: ");
        return e_failure;
    }
    char *ptr;
    ptr=strchr(argv[2],'.');
    if(ptr!=NULL)
    {
        if(strcmp(ptr,".bmp")==0)// check whether the input file is .bmp file 
        {
            decInfo->stego_image_fname=argv[2]; // Stores stego image file name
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
    // Check ehether user provided output file name
    if(argv[3]!=NULL)
    {
        strcpy(decInfo->output_fname,argv[3]);
    }
    else
    {
        strcpy(decInfo->output_fname,"decoded_output");
    }
    return e_success;

}
// This function controls the decoding process
Status do_decoding(DecodeInfo*decInfo)
{
    Status ret=open_decode_files(decInfo);// Open stego image file
    if(ret==e_success)
    {
        printf("Open files was Done\n");
        char data;
        char buffer[8];
        fread(buffer,1,8,decInfo->fptr_stego_image);
         Status ret=decode_byte_from_lsb(&data,buffer);
        if(ret==e_success)
        {
            printf("Decode bytes was done\n");
            fseek(decInfo->fptr_stego_image,54,SEEK_SET);// Skip the BMP header
            Status ret=decode_magic_string(MAGIC_STRING,decInfo);// Decode the magic string
            if(ret==e_success)
            {
               
                printf("Magic string was decoded\n");
                
                Status ret=decode_secret_file_extn_size(&decInfo->size_secret_file_extn,decInfo);//Decode secret file extention size
                if(ret==e_success)
                {
                    //printf("Extension size = %ld\n", decInfo->size_secret_file_extn);
                    printf("Decoded secret file extn size was done\n");

                     Status ret=decode_secret_file_extn(decInfo->extn_secret_file,decInfo);// Decode secret file extention
                    if(ret==e_success)
                    {
                       
                        printf("Decoded secret extn\n");
                         Status ret=decode_secret_file_size(&decInfo->size_secret_file,decInfo);
                        if(ret==e_success)
                        {
                            printf("Decoded secret file size\n");
                            
                            Status ret=decode_secret_file_data(decInfo);
                            if(ret==e_success)
                            {
                                printf("Decoded secret file data was done\n");
                            }
                            else
                            {
                                printf("Error: in decoding secret file data\n");
                            }
                        }
                        else
                        {
                            printf("Error: in decoding secret file size\n");
                        }
                    }
                    else
                    {
                        printf("Error: in decoding secret file extn\n");
                    }
                }
                else
                {
                    printf("Error: in decoding secret file extn size\n");
                }
            }
            else
            {
                printf("Error: In decoding of magic string\n");
            }
        }
        else
        {
            printf("Error: in decoding\n");
        }

    }
    else
    {
        printf("Error: In open files\n");
    }
}
//This function opems the stego image file for decoding
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image=fopen(decInfo->stego_image_fname,"r");
    if(decInfo->fptr_stego_image==NULL)
    {
        printf("Error: Unable to open file\n");
        return e_failure;
    }
    decInfo->fptr_output=fopen(decInfo->output_fname,"w");
    if(decInfo->fptr_output==NULL)
    {
        printf("Error: ");
        return e_failure;
    }

    return e_success;
}
//
Status decode_byte_from_lsb(char *data,char *image_buffer)
{
    *data=0;
    for(int i=0;i<8;i++)
    {
        char bit=image_buffer[i]&1;
        *data=*data|(bit<<i);
    }

    return e_success;
}
//This function decode magic string from LSB and compares with original
Status decode_magic_string(char *magic_string,DecodeInfo *decInfo)
{
    char buffer[8];
    char decode_magic[10];
    int i;
    for(i=0;i<strlen(MAGIC_STRING);i++)
    {
        if(fread(buffer,1,8,decInfo->fptr_stego_image)!=8)
        return e_failure;
        decode_byte_from_lsb(&decode_magic[i],buffer);
        
    }
    decode_magic[i]='\0';
     
    if(strcmp(decode_magic,MAGIC_STRING)!=0)
        return e_failure;
     
    return e_success;
}
//This function decodes the secret file extention size
Status decode_secret_file_extn_size(long *extn_size,DecodeInfo *decInfo)
{
    char buffer[8];
    int i;
   *extn_size=0;
    for(i=0;i<4;i++)
    {
        if(fread(buffer,1,8,decInfo->fptr_stego_image)!=8)
        return e_failure;
        char byte;
        decode_byte_from_lsb(&byte,buffer);

        *extn_size |= (unsigned char)byte << (8 * i);
       
    }
    return e_success;
}
// This function decodes the secret file extention
Status decode_secret_file_extn(char *extn,DecodeInfo *decInfo)
{
    char buffer[8];
    int i;
    for(i=0;i<decInfo->size_secret_file_extn;i++)
    {
        fread(buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&extn[i],buffer);  
    }
    extn[i]='\0';
    //Attach extention to output file name
    strcat(decInfo->output_fname,extn);
    return e_success;
}
// This function decodes the size of secret file
Status decode_secret_file_size(long *file_size, DecodeInfo *decInfo)
{
    char buffer[8];
    *file_size = 0;

    for(int i = 0; i < 4; i++)
    {
        if(fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        char byte;
        decode_byte_from_lsb(&byte, buffer);

        *file_size |= (unsigned char)byte << (8 * i);
    }

    return e_success;
}
// This function decodes the secret file data and stores in output file
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char data;
    for(int i=0;i<decInfo->size_secret_file;i++)
    {
        fread(buffer,1,8,decInfo->fptr_stego_image);
        decode_byte_from_lsb(&data,buffer);
        fwrite(&data,1,1,decInfo->fptr_output);
    }
    return e_success;
}
