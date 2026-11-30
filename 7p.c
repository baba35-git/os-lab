#include <stdio.h>
#define MAX 25

int nb, nf;
int blockSize[MAX], fileSize[MAX];

// 1 = First Fit, 2 = Best Fit, 3 = Worst Fit

void allocate(int strategy)
{
    int used[MAX] = {0}, alloc[MAX], frag[MAX];
    int i, j, pos;

    for (i = 0; i < nf; i++)
    {
        alloc[i] = -1;
        pos = -1;

        for (j = 0; j < nb; j++)
        {
            if (used[j] || blockSize[j] < fileSize[i])
                continue;

            // First Fit
            if (strategy == 1)
            {
                pos = j;
                break;
            }

            // Best Fit
            if (strategy == 2)
            {
                if (pos == -1 || blockSize[j] < blockSize[pos])
                    pos = j;
            }

            // Worst Fit
            if (strategy == 3)
            {
                if (pos == -1 || blockSize[j] > blockSize[pos])
                    pos = j;
            }
        }

        if (pos != -1)
        {
            alloc[i] = pos;
            used[pos] = 1;
            frag[i] = blockSize[pos] - fileSize[i];
        }
    }

    printf("\nFile_no\tFile_size\tBlock_no\tBlock_size\tFragment\n");

    for (i = 0; i < nf; i++)
    {
        printf("%d\t%d\t\t", i + 1, fileSize[i]);

        if (alloc[i] != -1)
            printf("%d\t\t%d\t\t%d\n",
                   alloc[i] + 1,
                   blockSize[alloc[i]],
                   frag[i]);
        else
            printf("Not Allocated\n");
    }
}

int main()
{
    int i, choice;

    printf("Enter the number of blocks: ");
    scanf("%d", &nb);

    printf("Enter the number of files: ");
    scanf("%d", &nf);

    printf("\nEnter the size of the blocks:-\n");

    for (i = 0; i < nb; i++)
    {
        printf("Block %d: ", i + 1);
        scanf("%d", &blockSize[i]);
    }

    printf("Enter the size of the files:-\n");

    for (i = 0; i < nf; i++)
    {
        printf("File %d: ", i + 1);
        scanf("%d", &fileSize[i]);
    }

    do
    {
        printf("\n1. First Fit\n2. Best Fit\n3. Worst Fit\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\n--- First Fit ---");
                allocate(1);
                break;

            case 2:
                printf("\n--- Best Fit ---");
                allocate(2);
                break;

            case 3:
                printf("\n--- Worst Fit ---");
                allocate(3);
                break;

            case 4:
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 4);

    return 0;
}
