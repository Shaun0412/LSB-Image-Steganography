#include "encode.h"
#include "types.h"
#include "common.h"
#include "decode.h"

OperationType check_operation_type(char const *type)
{
   
    if(!(strcmp(type,"-e")))
        return e_encode;
    
    if(!(strcmp(type,"-d")))
        return e_decode;
    
    return e_unsupported;   
}

int main(int argc, char *argv[])
{
    if(argc < 3)
    {
        printf("Sufficient arguments needed \n");
        return e_failure;
    }
    //printf("HI");
    
    OperationType ret = check_operation_type(argv[1]);
    if(ret == e_encode)
    {
        
        EncodeInfo encInfo;
        if((read_and_validate_encode_args(argc,argv,&encInfo))==e_success)
        {
            printf("Read and validated \n");
            if((do_encoding(&encInfo))==e_success)
            {
                printf("Data encoded successfully\n");
                fclose(encInfo.fptr_src_image);
                fclose(encInfo.fptr_secret);
                fclose(encInfo.fptr_stego_image);
                return e_success;
            }
            else
            {
                printf("Encoding failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("Failed to read and validate command\n");
            return e_failure;
        }
        
        
    }
    else if(ret == e_decode)
    {
        decodedInfo decInfo;
        if((read_and_validate_decode_args(argc,argv,&decInfo)) == e_success)
        {
            printf("File read and validated successfully\n");
            if((do_decoding(&decInfo))==e_success)
            {
                printf("Message decoded successfully \n");
                
                fclose(decInfo.fptr_encoded_image);
                fclose(decInfo.fptr_secret);
                
                return e_success;
            }

        }
        
    }


    else if(ret == e_unsupported)
    {
        printf("Unsupported operation selected, please type -e for encoding -d for decoding\n");
        return e_failure;
    }


    
    
}
