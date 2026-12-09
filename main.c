#include<stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"

int main(int argc,char *argv[])
{
    if(argc<2)
    {
        printf("Error,there are no arguments to perform!!\n");
        return 0;
    }
    OperationType ret=check_operation_type(argv);
    //if re-->e_encode
    if(ret==e_encode)
    {
        EncodeInfo encInfo;// Structure for encoding information
        Status ret=read_and_validate_encode_args(argv,&encInfo);
        //if re-->e_success
        if(ret==e_success)
        {
            //perform encoding
           do_encoding(&encInfo);
        }
        else
        {
            printf("Error in encoding\n");
        }
        
    }
    else if(ret==e_decode)
    {
       DecodeInfo decInfo;// Structure for decoding information
       Status ret=read_and_validate_decode_args(argv,&decInfo);

       if(ret==e_success)
       {
        //Perform decoding
        do_decoding(&decInfo);
       }
    }
    else
    {
        printf("ERROR: In decoding\n");
        return e_failure;
    }
}


OperationType check_operation_type(char *argv[])
{
    //if argv --> -e
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
