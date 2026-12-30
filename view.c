#include<stdio.h>
#include<string.h>
#include "view.h"
#include "types.h"


// Status to_view(ToviewInfo *Toview)
// {
   
// }


Status open_files(ToviewInfo *Toview)
{
    if (Toview->mp3_fname == NULL)
    {
        printf("Error: File name not provided\n");
        return failure;
    }

    Toview->fptr_mp3_file = fopen(Toview->mp3_fname, "rb");

    if (Toview->fptr_mp3_file == NULL)
    {
        printf("Error: Failed to open the file %s\n", Toview->mp3_fname);
        return failure;
    }

    return success;
}

Status check_ID3_tag(ToviewInfo *Toview)
{
    unsigned char tag[3];

    fseek(Toview->fptr_mp3_file, 0, SEEK_SET);

    if (fread(tag, 1, 3, Toview->fptr_mp3_file) != 3)
    {
        printf("Error reading file\n");
        return failure;
    }

    if (memcmp(tag, "ID3", 3) == 0)
    {
        printf("ID3 tag found\n");
        return success;
    }
    else
    {
        printf("ID3 tag not found\n");
        return failure;
    }
}

Status check_version(ToviewInfo *Toview)
{
    unsigned char version[2];

    if (fread(version, 1, 2, Toview->fptr_mp3_file) != 2)
    {
        printf("Error reading version\n");
        return failure;
    }

    printf("ID3 Version: 2.%d.%d\n", version[0], version[1]);

    if (version[0] == 3)
    {
        printf("ID3v2.3 detected\n");

        printf("-------------------------------------------------------------------------------\n");
        printf("MP3 Tag Reader and Editor for ID3v2\n");
        printf("-------------------------------------------------------------------------------\n");
        return success;
    }
    else
    {
        printf("Unsupported ID3 version\n");
        return failure;
    }
}

Status mp3_view(ToviewInfo *Toview)
{
    char frame_id[5];
    unsigned char frame_size_arr[4];
    unsigned int frame_size;
    char data[300]; // safe buffer
    unsigned int bytes_read = 0;

    while (bytes_read < Toview->size)
    {
        // Read Frame ID
        fread(frame_id, 1, 4, Toview->fptr_mp3_file);
        frame_id[4] = '\0';

        // Read Frame Size
        fread(frame_size_arr, 1, 4, Toview->fptr_mp3_file);
        frame_size = convert_Big_Endian(frame_size_arr);

        // Skip Flags
        fseek(Toview->fptr_mp3_file, 2, SEEK_CUR);

        // Safety check
        if (frame_size > 0 && frame_size < sizeof(data))
        {
            fread(data, 1, frame_size, Toview->fptr_mp3_file);
            data[frame_size] = '\0';

            if (strcmp(frame_id, "TIT2") == 0)
                printf("Title   : %s\n", data + 1);

            else if (strcmp(frame_id, "TPE1") == 0)
                printf("Artist  : %s\n", data + 1);

            else if (strcmp(frame_id, "TALB") == 0)
                printf("Album   : %s\n", data + 1);

            else if (strcmp(frame_id, "TYER") == 0)
                printf("Year    : %s\n", data + 1);

            else if (strcmp(frame_id, "TCON") == 0)
                printf("Genre   : %s\n", data + 1);

            else if (strcmp(frame_id, "COMM") == 0)
                printf("Comment : %s\n", data + 1);
                }
        else
        {
            // Skip large or unknown frames
            fseek(Toview->fptr_mp3_file, frame_size, SEEK_CUR);
        }

        bytes_read += 10 + frame_size;
    }
    printf("-------------------------------------------------------------------------------\n");

    return success;
}
