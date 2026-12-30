#ifndef EDIT_H
#define EDIT_H

#include <stdio.h>
#include "types.h"

typedef struct _Toedit
{
    char *edit_mp3_fname;
    FILE *fptr_edit_mp3_file;
    unsigned int e_size;
    char tag[5];
    int flag;
    char *temp_mp3_fname;
    FILE *fptr_temp_mp3_file;
    uint argv_size;
} ToeditInfo;

Status open_files_for_edit(ToeditInfo *Toedit);
Status check_ID3_tag_for_edit(ToeditInfo *Toedit);
Status set_flag(ToeditInfo *Toedit, char *argv[]);
Status mp3_edit(ToeditInfo *Toedit, char *argv[]);
Status copy_remaining_data(ToeditInfo *Toedit);
Status copy_temp_to_org(ToeditInfo *Toedit);
Status to_edit(ToeditInfo *Toedit, char *argv[]);

#endif
