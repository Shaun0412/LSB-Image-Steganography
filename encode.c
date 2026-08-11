
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

Status read_and_validate_encode_args(int argc,char *argv[], EncodeInfo *encInfo)
{
    if(argc<4)
    {
        printf("ERROR : Insufficient number of arguments\n");
        return e_failure;
    }
    char* final_dot= strrchr(argv[2],'.');
    if(final_dot==NULL || (strcmp(final_dot,".bmp")))
    {
        printf("Enter a .bmp file as source");
        return e_failure;
    }
   

    final_dot = strrchr(argv[3],'.');
    if(final_dot == NULL)
    {
        printf("Secret file has no extension\n");
        return e_failure;
    }
    strcpy(encInfo->extn_secret_file,final_dot); //this stores the extension of the secret file
    if(argv[4]!=NULL)
    {
        final_dot= strrchr(argv[4],'.');
        if(final_dot==NULL || (strcmp(final_dot,".bmp")))
        {
            printf("Enter a .bmp file to store encoded image\n");
            return e_failure;
        }
        else
            encInfo->stego_image_fname = argv[4];
    }
    else
        encInfo->stego_image_fname="stego.bmp"; //default stego file name
    encInfo->src_image_fname=argv[2];
    encInfo->secret_fname = argv[3];

    return e_success;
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
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname,"rb");
    if(encInfo->fptr_secret == NULL)
    {
        perror("fopen secret file");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname,"wb");
    if(encInfo->fptr_stego_image == NULL)
    {
        perror("fopen stego image file");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);
        return  e_failure;
    }

    // No failure return e_success
    return e_success;
}

uint get_image_size_for_bmp(FILE *fptr_image)
{
    fseek(fptr_image,18,SEEK_SET); //18th byte in header is width info, 22nd is height both are int
    uint width;
    fread(&width,sizeof(int),1,fptr_image);
    uint height;
    fread(&height,sizeof(int),1,fptr_image);
    rewind(fptr_image);

    return 54+(3 * height * width); //because R,G and B of a pixel takes 3 bytes total(1Byte each)
 
}

uint get_file_size(FILE *fptr_file)
{
    fseek(fptr_file,0,SEEK_END);
    uint size = ftell(fptr_file); //returns current position of file pointer.
    rewind(fptr_file);
    return size;
}

Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if(encInfo->image_capacity > (54+8*(strlen(MAGIC_STRING)+sizeof(int)+strlen(encInfo->extn_secret_file)+sizeof(long)+encInfo->size_secret_file)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    
    
    if(fread(header,54,1,fptr_src_image)!=1)
    {
        perror("Header reading failure");
        return e_failure;
    }
    if(fwrite(header,54,1,fptr_dest_image)!=1)
    {
        perror("Header writing failure");
        return e_failure;
    }
    
    return e_success;

}
/* Encode function, which does the real encoding */
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buff[8];
    for(int i=0;i<size;i++)
    {
        if((fread(buff,8,1,fptr_src_image))!=1)
        {
            return e_failure;
        }
        if((encode_byte_to_lsb(data[i],buff))!=e_success)
        {
            printf("ERROR: byte to LSB encoding \n");
            return e_failure;
        }
        if((fwrite(buff,8,1,fptr_stego_image))!=1)
        {
            return e_failure;
        }


    }
    return e_success;
    


}

/* Encode a byte into LSB of image data array */
Status encode_byte_to_lsb(unsigned char data, char *image_buffer)
{
    int bit = 0;
    for(int i=0;i<8;i++)
    {
        bit = ((1u<<(7-i))&data)>>(7-i);
        image_buffer[i] &= (~(1u<<0));
        image_buffer[i] |= bit;
    }
    return e_success;

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if((encode_data_to_image(magic_string,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        printf("Magic String succesfully encoded\n");
        return e_success;
    }
    return e_failure;
}
Status encode_secret_file_extension_size(int extension_size, EncodeInfo *encInfo)
{
    if((encode_data_to_image((const char *)&extension_size,sizeof(extension_size),encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        printf("Secret file extension size succesfully encoded\n");
        return e_success;
    }
    return e_failure;

}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if((encode_data_to_image((char*)file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        printf("Secret file extension encoded succesfully\n");
        return e_success;
    }
    return e_failure;

}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    if((encode_data_to_image((char *)&file_size,sizeof(file_size),encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        printf("Secret file size encoded succesfully\n");
        return e_success;
    }
    return e_failure;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int size= encInfo->size_secret_file;
    char buff[size];
    if(fread(buff,size,1,encInfo->fptr_secret)!=1)
    {
        printf("Secret file data reading failed\n");
        return e_failure;
    }
    if((encode_data_to_image(buff,size,encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_success)
    {
        printf("Secret file data encoded successfully\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buff[MAX_IMAGE_BUF_SIZE];
    int bytes_read=0;
    while((bytes_read=fread(buff,1,MAX_IMAGE_BUF_SIZE,fptr_src))>0)
    {
        if(fwrite(buff,1,bytes_read,fptr_dest)!=bytes_read)
        {
            return e_failure;
        }
    }
    
    printf("Image data copied succesfully\n");
    return e_success;
}




Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo)==e_failure)
    {
        printf("Error opening files\n");
        return e_failure;
    }
    else
    {
        printf("Files opened successfully\n");
    }
    if((check_capacity(encInfo))==e_failure)
    {
        printf("ERROR: Source file capacity not sufficient\n");
        return e_failure;

    }
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_failure)
    {
        printf("ERROR : Copying header\n");
        return e_failure;
    }
    if((encode_magic_string(MAGIC_STRING,encInfo))==e_failure)
    {
        printf("ERROR : Encoding of MAGIC STRING\n");
        return e_failure;
    }
    if(encode_secret_file_extension_size(strlen(encInfo->extn_secret_file),encInfo)==e_failure)
    {
        printf("ERROR: Encoding of secret file extension size\n");
        return e_failure;
    }
    if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)== e_failure)
    {
        printf("ERROR : Encoding of secret file extension\n");
        return e_failure;

    }
    if((encode_secret_file_size(encInfo->size_secret_file,encInfo))== e_failure)
    {
        printf("ERROR : Encoding of secret file size\n");
        return e_failure;
    }
    if((encode_secret_file_data(encInfo))==e_failure)
    {
        printf("ERROR : Encoding of secret file data\n");
        return e_failure;
    }
    if((copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image))==e_failure)
    {
        printf("ERROR : Copying image data\n");
        return e_failure;
    }
    return e_success;

}