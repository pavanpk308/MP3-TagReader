
#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"
#include "types.h"

int main()
{
    ToviewInfo Toview;
    ToeditInfo Toedit;

    char filename[100];
    char option[5];
    char new_data[100];

    int choice;

    printf("1.View\n2.Edit\n3.Help\n");
    printf("Enter the operation : ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1: // VIEW
        {
            printf("Enter mp3 file name: ");
            scanf("%s", filename);

            Toview.mp3_fname = filename;

            if (open_files(&Toview) == success)
            {
                if (check_ID3_tag(&Toview) == success)
                {
                    check_version(&Toview);

                    /* Skip the one-byte ID3 header flags before reading tag size. */
                    fseek(Toview.fptr_mp3_file, 1, SEEK_CUR);

                    /* Read the four-byte synchsafe tag size. */
                    unsigned char size_arr[4];
                    fread(size_arr, 1, 4, Toview.fptr_mp3_file);

                    Toview.size = (size_arr[0] << 21) |
                                  (size_arr[1] << 14) |
                                  (size_arr[2] << 7) |
                                  size_arr[3];


                    mp3_view(&Toview);
                }
            }
            break;
        }

        case 2: // EDIT
        {
            printf("Enter mp3 file name: ");
			fflush(stdout);
			scanf("%99s", filename);

            printf("Enter option (-t/-a/-A/-y/-G/-c): ");
            scanf("%s", option);

            printf("Enter new data: ");
            scanf(" %[^\n]", new_data);  // read full line

            Toedit.edit_mp3_fname = filename;

            /* Simulate argv */
            char *argv_fake[4] = { "mp3_tag_reader", "-e", NULL, NULL };
            argv_fake[2] = option;
            argv_fake[3] = new_data;

            if (to_edit(&Toedit, argv_fake) == success)
            {
                printf("Edit done successfully\n");
            }
            else
            {
                printf("Edit failed\n");
            }

            break;
        }

        case 3:
        {
            printf("\nHELP MENU\n");
            printf("-t : Edit Title\n");
            printf("-a : Edit Artist\n");
            printf("-A : Edit Album\n");
            printf("-y : Edit Year\n");
            printf("-c : Edit Comment\n");
            break;
        }

        default:
            printf("Invalid choice\n");
    }

    return 0;
}


// #include <stdio.h>
// #include <string.h>
// #include "view.h"
// #include "edit.h"

// int main(int argc,char *argv[])
// {
//     ToviewInfo Toview;
//     ToeditInfo Toedit;


// 	int choice;

// 	printf("1.View\n2.Edit\n3.Help\n");
// 	printf("Enter the operation : ");
// 	scanf("%d",&choice);


// 	switch(choice)
// 	{
// 		case 1: // view operation
// 		printf("Enter mp3 file name: ");
// 		scanf("%s", Toview.mp3_fname);

// 		if (open_files(&Toview) == success)
// 		{
// 			if (check_ID3_tag(&Toview) == success)
// 			{
// 				check_version(&Toview);
// 				fseek(Toview.fptr_mp3_file, 5, SEEK_CUR);
// 				mp3_view(&Toview);
// 			}
// 		}
// 		break;

// 	case 2:
// 		// printf("Enter the mp3 file name: ");
// 		// scanf("%s", Toedit.edit_mp3_fname);

// 		// if(open_files_for_edit())
// 		// open_files_for_edit(&Toedit);
// 		// break;

// 	case 3:
// 		// printf()
// 		break;

// 	default:
// 		printf("Invalid choice\n");
// 	}

// 	return 0;
// }