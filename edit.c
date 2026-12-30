
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "edit.h"
#include "types.h"

#define HEADER_SIZE 10
#define FRAME_HEADER_SIZE 10

/* Convert Big Endian to integer */
unsigned int convert_Big_Endian(unsigned char *data)
{
    return ((unsigned int)data[0] << 24) | ((unsigned int)data[1] << 16) |
           ((unsigned int)data[2] << 8)  | (unsigned int)data[3];
}

/* Convert integer to Big Endian */
void convert_to_big_endian(unsigned int size, unsigned char *arr)
{
    arr[0] = (size >> 24) & 0xFF;
    arr[1] = (size >> 16) & 0xFF;
    arr[2] = (size >> 8) & 0xFF;
    arr[3] = size & 0xFF;
}

/* Read Synchsafe integer */
unsigned int read_synchsafe(unsigned char *data)
{
    return ((unsigned int)(data[0] & 0x7F) << 21) | ((unsigned int)(data[1] & 0x7F) << 14) |
           ((unsigned int)(data[2] & 0x7F) << 7) | (unsigned int)(data[3] & 0x7F);
}

/* Write Synchsafe integer */
void write_synchsafe(unsigned int size, unsigned char *arr)
{
    arr[0] = (size >> 21) & 0x7F;
    arr[1] = (size >> 14) & 0x7F;
    arr[2] = (size >> 7) & 0x7F;
    arr[3] = size & 0x7F;
}

/* Open files */
Status open_files_for_edit(ToeditInfo *Toedit)
{
    Toedit->fptr_edit_mp3_file = fopen(Toedit->edit_mp3_fname, "rb");

    if (Toedit->fptr_edit_mp3_file == NULL)
    {
        perror("Error opening source file");
        return failure;
    }

    Toedit->temp_mp3_fname = "temp.mp3";

    Toedit->fptr_temp_mp3_file = fopen(Toedit->temp_mp3_fname, "wb");

    if (Toedit->fptr_temp_mp3_file == NULL)
    {
        perror("Error opening temporary file");
        fclose(Toedit->fptr_edit_mp3_file);
        Toedit->fptr_edit_mp3_file = NULL;
        return failure;
    }

    return success;
}

/* Check ID3 tag */
Status check_ID3_tag_for_edit(ToeditInfo *Toedit)
{
    unsigned char tag[3];

    rewind(Toedit->fptr_edit_mp3_file);

    if (fread(tag, 1, 3, Toedit->fptr_edit_mp3_file) != 3)
    {
        return failure;
    }

    if (memcmp(tag, "ID3", 3) == 0)
    {
        return success;
    }

    printf("No ID3 tag found\n");
    return failure;
}

/* Set flag based on argument */
Status set_flag(ToeditInfo *Toedit, char *argv[])
{
    if (strcmp(argv[2], "-t") == 0)
        strcpy(Toedit->tag, "TIT2");

    else if (strcmp(argv[2], "-a") == 0)
        strcpy(Toedit->tag, "TPE1");

    else if (strcmp(argv[2], "-A") == 0)
        strcpy(Toedit->tag, "TALB");

    else if (strcmp(argv[2], "-y") == 0)
        strcpy(Toedit->tag, "TYER");

    else if (strcmp(argv[2], "-G") == 0)
        strcpy(Toedit->tag, "TCON");

    else if (strcmp(argv[2], "-c") == 0)
        strcpy(Toedit->tag, "COMM");

    else
        return failure;

    return success;
}

/* Editing logic */
Status mp3_edit(ToeditInfo *Toedit, char *argv[])
{
    unsigned char header[HEADER_SIZE];
    unsigned char frame_header[FRAME_HEADER_SIZE];

    unsigned int tag_size;
    unsigned int old_frame_size;
    unsigned int new_frame_size;

    unsigned int bytes_read = 0;

    long frame_size_difference = 0;

    int found = 0;

    const char *new_value = argv[3];
    size_t value_len = strlen(new_value);

    unsigned char *payload = NULL;
    unsigned char *new_payload = NULL;

    if (fseek(Toedit->fptr_edit_mp3_file, 0, SEEK_SET) != 0)
    {
        return failure;
    }

    if (fread(header, 1, HEADER_SIZE, Toedit->fptr_edit_mp3_file) != HEADER_SIZE)
    {
        return failure;
    }

    /* Check ID3v2.3 */
    if (memcmp(header, "ID3", 3) != 0 || header[3] != 3)
    {
        printf("Only ID3v2.3 files are supported\n");
        return failure;
    }

    tag_size = read_synchsafe(header + 6);

    /* Copy header initially */
    if (fwrite(header, 1, HEADER_SIZE, Toedit->fptr_temp_mp3_file) != HEADER_SIZE)
    {
        return failure;
    }

    /* Read frames */
    while (bytes_read + FRAME_HEADER_SIZE <= tag_size)
    {
        if (fread(frame_header, 1, FRAME_HEADER_SIZE, Toedit->fptr_edit_mp3_file) != FRAME_HEADER_SIZE)
        {
            return failure;
        }

        char frame_id[5];

        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';

        /* Check padding */
        if (frame_id[0] == '\0')
        {
            if (fwrite(frame_header, 1, FRAME_HEADER_SIZE, Toedit->fptr_temp_mp3_file) != FRAME_HEADER_SIZE)
        {    
            return failure;
        }

            bytes_read += FRAME_HEADER_SIZE;

            while (bytes_read < tag_size)
            {
                int ch = fgetc(Toedit->fptr_edit_mp3_file);

                if (ch == EOF)
                {
                    return failure;
                }

                if (fputc(ch, Toedit->fptr_temp_mp3_file) == EOF)
                {
                    return failure;
                }

                bytes_read++;
            }

            break;
        }

        old_frame_size = convert_Big_Endian(frame_header + 4);

        /* Validate frame size */
        if (old_frame_size > tag_size - bytes_read - FRAME_HEADER_SIZE)
        {
            printf("Invalid frame size: %s\n", frame_id);
            return failure;
        }

        payload = malloc(old_frame_size ? old_frame_size : 1);

        if (payload == NULL)
        {
            return failure;
        }

        if (fread(payload, 1, old_frame_size,
                  Toedit->fptr_edit_mp3_file) != old_frame_size)
        {
            free(payload);
            return failure;
        }

        /* Requested frame found */
        if (strcmp(frame_id, Toedit->tag) == 0)
        {
            size_t prefix_len =
                (strcmp(frame_id, "COMM") == 0) ? 5 : 1;

            if (value_len > 0x0FFFFFFF - prefix_len)
            {
                free(payload);
                return failure;
            }

            new_frame_size = value_len + prefix_len;

            new_payload = calloc(new_frame_size ? new_frame_size : 1, 1);

            if (new_payload == NULL)
            {
                free(payload);
                return failure;
            }

            /* Encoding byte */
            new_payload[0] = 0;

            if (strcmp(frame_id, "COMM") == 0)
            {
                /* Language */
                memcpy(new_payload + 1, "eng", 3);

                /* Empty description terminator */
                new_payload[4] = 0;

                /* Comment */
                memcpy(new_payload + 5, new_value, value_len);
            }
            else
            {
                memcpy(new_payload + 1, new_value, value_len);
            }

            /* Calculate frame-size difference */
            frame_size_difference =
                (long)new_frame_size - (long)old_frame_size;

            /* Update frame size */
            convert_to_big_endian(new_frame_size,
                                  frame_header + 4);

            if (fwrite(frame_header, 1, FRAME_HEADER_SIZE, Toedit->fptr_temp_mp3_file) != FRAME_HEADER_SIZE ||
                fwrite(new_payload, 1, new_frame_size, Toedit->fptr_temp_mp3_file) != new_frame_size)
            {
                free(payload);
                free(new_payload);
                return failure;
            }

            found = 1;

            free(new_payload);
            new_payload = NULL;
        }
        else
        {
            /* Copy unchanged frame */
            if (fwrite(frame_header, 1, FRAME_HEADER_SIZE, Toedit->fptr_temp_mp3_file) != FRAME_HEADER_SIZE ||
                fwrite(payload, 1, old_frame_size, Toedit->fptr_temp_mp3_file) != old_frame_size)
            {
                free(payload);
                return failure;
            }
        }

        free(payload);
        payload = NULL;

        bytes_read += FRAME_HEADER_SIZE + old_frame_size;
    }

    if (!found)
    {
        printf("Requested frame %.4s not found\n", Toedit->tag);
        return failure;
    }

    /* Update ID3 header size */
    {
        unsigned int updated_tag_size =
            (unsigned int)((long)tag_size + frame_size_difference);

        unsigned char size_bytes[4];

        if (updated_tag_size > 0x0FFFFFFF)
        {
            return failure;
        }

        write_synchsafe(updated_tag_size, size_bytes);

        if (fseek(Toedit->fptr_temp_mp3_file, 6, SEEK_SET) != 0)
        {
            return failure;
        }

        if (fwrite(size_bytes, 1, 4, Toedit->fptr_temp_mp3_file) != 4)
        {
            return failure;
        }

        if (fseek(Toedit->fptr_temp_mp3_file, 0, SEEK_END) != 0)
        {
            return failure;
        }
    }

    return success;
}

/* Copy remaining audio data */
Status copy_remaining_data(ToeditInfo *Toedit)
{
    unsigned char buffer[4096];

    size_t count;

    while ((count = fread(buffer, 1, sizeof(buffer), Toedit->fptr_edit_mp3_file)) > 0)
    {
        if (fwrite(buffer, 1, count, Toedit->fptr_temp_mp3_file) != count)
        {   
            return failure;
        }
    }

    return ferror(Toedit->fptr_edit_mp3_file) ? failure : success;
}

/* Replace original file */
Status copy_temp_to_org(ToeditInfo *Toedit)
{
    if (fclose(Toedit->fptr_edit_mp3_file) != 0)
    {
        return failure;
    }

    Toedit->fptr_edit_mp3_file = NULL;

    if (fclose(Toedit->fptr_temp_mp3_file) != 0)
    {
        return failure;
    }

    Toedit->fptr_temp_mp3_file = NULL;

    /* Rename replaces existing destination on POSIX systems */
    if (rename(Toedit->temp_mp3_fname, Toedit->edit_mp3_fname) != 0)
    {
        perror("Unable to replace original MP3");
        return failure;
    }

    return success;
}

/* Main edit function */
Status to_edit(ToeditInfo *Toedit, char *argv[])
{
    if (Toedit == NULL || argv == NULL || argv[2] == NULL || argv[3] == NULL)
    {
        return failure;
    }

    if (set_flag(Toedit, argv) == failure)
    {
        printf("Invalid option\n");
        return failure;
    }

    if (open_files_for_edit(Toedit) == failure)
    {
        return failure;
    }

    if (check_ID3_tag_for_edit(Toedit) == failure)
    {
        goto error;
    }

    if (mp3_edit(Toedit, argv) == failure)
    {
        goto error;
    }

    if (copy_remaining_data(Toedit) == failure)
    {
        goto error;
    }

    if (copy_temp_to_org(Toedit) == failure)
    {
        return failure;
    }

    printf("Edit successful\n");

    return success;

error:

    if (Toedit->fptr_edit_mp3_file != NULL)
    {
        fclose(Toedit->fptr_edit_mp3_file);
        Toedit->fptr_edit_mp3_file = NULL;
    }

    if (Toedit->fptr_temp_mp3_file != NULL)
    {
        fclose(Toedit->fptr_temp_mp3_file);
        Toedit->fptr_temp_mp3_file = NULL;
    }

    remove(Toedit->temp_mp3_fname);

    return failure;
}
