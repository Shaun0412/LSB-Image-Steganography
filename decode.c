#include "decode.h"

/*Read and validate the source files provided*/
Status read_and_validate_decode_args(int argc,char *argv[],decodedInfo* decInfo)
{
    if(argc<3)
    {
        printf("Enter sufficient arguments\n");
        return e_failure;
    }
    char *last_dot;
    if((last_dot=strrchr(argv[2],'.'))== NULL)
    {
        printf("Enter encoded image file_name and extension\n");
    }
    /*Checks whether file is .bmp*/
    if(strcmp(last_dot,".bmp") != 0)
    {
        printf("Enter a .bmp filename\n");
        return e_failure;
    }
    /*Store encoded image filename*/
    decInfo->encoded_image_fname = argv[2];
    return e_success;

}

/*Extracts 1 byte of data from 8 bytes of data in the image*/
char decode_lsb_to_byte(const char *bytes)
{
    char data=0;
    for(int i=0;i<8;i++)
    {  
        data |= (bytes[i]&1)<<(7-i);/*Extract LSB and place it in correct position*/
    }
    return data;

}

/*Decodes "size" of data from the image*/
Status decode_image_to_data(decodedInfo* decInfo,char * buff,const int size)
{
    char bytes[8];
    for(int i=0;i<size;i++)
    {
        if((fread(bytes,8,1,decInfo->fptr_encoded_image))!=1)//reads 8 bytes of data in the image and saves in bytes
        {
            return e_failure;
        }

        buff[i]= decode_lsb_to_byte(bytes); // a character is returned from the image for each call of the fn
    }
    return e_success;
}

/*Decoding magic string*/
Status decode_magic_string(decodedInfo* decInfo,char* magic_string)
{

    char buff[strlen(magic_string)+1];
    if(decode_image_to_data(decInfo,buff,strlen(magic_string))==e_success)
    {
        buff[strlen(magic_string)]='\0';//appends last character as \0
        if(strcmp(buff,magic_string)!=0) //if the MAGIC_STRING is not present in the image.
        {
            return e_failure;
        }
        else
        {
            return e_success;
        }
    }  
    return e_failure;
}

/*Decodes size of the extension*/
Status decode_extension_size(decodedInfo* decInfo)
{
    int ext_size;
    
    if(decode_image_to_data(decInfo,(char*)&ext_size,sizeof(ext_size))==e_success)
    {
        decInfo->size_secret_file_extension=ext_size;//saves the size of the extension into the main struct 
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
/*Decodes the extension as per the size decoded*/
Status decode_secret_file_extension(decodedInfo* decInfo)
{
    
    if(decode_image_to_data(decInfo,decInfo->secret_file_extn,decInfo->size_secret_file_extension)==e_success)
    {
        return e_success;
    }
    return e_failure;

}

Status decode_secret_file_size(decodedInfo* decInfo)
{
    if((decode_image_to_data(decInfo,(char *)&decInfo->size_secret_file,sizeof(decInfo->size_secret_file)))==e_success)
    {
        return e_success;
    }
    return e_failure;

}

Status decode_message(decodedInfo* decInfo)
{
    /*Allocate memory based on decoded secret file size*/
    char* buf=malloc(decInfo->size_secret_file);
    if(buf == NULL)
    {
        return e_failure;
    }
    /*Decode message data*/
    if(decode_image_to_data(decInfo,buf,decInfo->size_secret_file)== e_success)
    {
        if((fwrite(buf,decInfo->size_secret_file,1,decInfo->fptr_secret))==1)
        {
            return e_success;
        }
        else{
            printf("ERROR : Writing to secret file\n");
            return e_failure;
        }
    }
    return e_failure;

}


Status do_decoding(decodedInfo* decInfo)
{
    /*Open encoded image*/
    decInfo->fptr_encoded_image=fopen(decInfo->encoded_image_fname,"rb");
    if(decInfo->fptr_encoded_image==NULL)
    {
        printf("Source file opening failed\n");
        return e_failure;
    }
    
    /*Skip the header*/
    if(fseek(decInfo->fptr_encoded_image,54,SEEK_SET)!=0)
    {
        printf("ERROR : Header skipping\n");
        return e_failure;
    }

    /*Decode magic_string*/
    if((decode_magic_string(decInfo,MAGIC_STRING))==e_failure)
    {
        printf("ERROR : Magic String does not match\n");
        return e_failure;
    }
    else
    {
        printf("Decoded magic string successfully\n");
    }


    /*Decoding size of extension*/
    if((decode_extension_size(decInfo))==e_failure)
    {
        printf("ERROR : Extension size decoding\n");
        return e_failure;
    }
    else
    {
        printf("Decoded size of secret file extension successfully\n");
    }

    /*Decode Secret file extension*/
    if((decode_secret_file_extension(decInfo))==e_failure)
    {
        printf("ERROR : Secret file extension decoding\n");
        return e_failure;
    }
    
    else
    {
        decInfo->secret_file_extn[decInfo->size_secret_file_extension]='\0';
        strcpy(decInfo->secret_fname,"message");
        strcat(decInfo->secret_fname,decInfo->secret_file_extn);
        decInfo->fptr_secret = fopen(decInfo->secret_fname,"wb");
        if(decInfo->fptr_secret==NULL)
        {
            printf("ERROR: Secret file creation\n");
            return e_failure;
        }
    }

    /*Decode secret file size*/
    if(decode_secret_file_size(decInfo)==e_failure)
    {
        printf("ERROR : Secret file size decoding\n");
        return e_failure;
    }

    /* decode the message*/
    if(decode_message(decInfo)==e_failure)
    {
        printf("ERROR : Secret File message decoding\n");
        return e_failure;
    }


    return e_success;
}

