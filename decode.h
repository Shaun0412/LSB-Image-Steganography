#include "common.h"


#define MAX_FILE_SUFFIX 10
#define MAX_FILE_NAME_SIZE  20


typedef struct 
{
    /*Source file */
    char *encoded_image_fname;
    FILE *fptr_encoded_image;

    /*Secret file*/
    char secret_fname[MAX_FILE_NAME_SIZE];
    FILE* fptr_secret;
    char secret_file_extn[MAX_FILE_SUFFIX];
    long size_secret_file;
    int size_secret_file_extension;
  
}decodedInfo;

/*Fn prototypes*/
Status read_and_validate_decode_args(int argc,char *argv[],decodedInfo*);
Status do_decoding(decodedInfo* decInfo);
Status decode_magic_string(decodedInfo* decInfo,char* magic_string);
Status decode_image_to_data(decodedInfo* decInfo,char * buff,const int size);
char decode_lsb_to_byte(const char *bytes);
Status decode_extension_size(decodedInfo* decInfo);
Status decode_secret_file_size(decodedInfo* decInfo);
Status decode_message(decodedInfo* decInfo);



