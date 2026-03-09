#include <stdlib.h>
#include <stdio.h>

#define PAGE_SIZE 1024
#define NUM_FRAMES 16

int main(void){
    //one process, 4 pages
    const int number_pages = 4;

    //Hardcoded page -> frame
    int page_table[] = {5,2,9,1};

    //Print page table (messages)
    printf("Paging Config:\n");
    printf("PAGE_SIZE = %d bytes \n", PAGE_SIZE);
    printf("NUM_FRAMES = %d (Physical memory = %d bytes)\n", NUM_FRAMES, NUM_FRAMES*PAGE_SIZE);


    printf("Page Table:\n");
    for (int p=0; p<number_pages;p++){
        printf(" Page %d | Frame: %d\n", p, page_table[p]);
    }
    printf("\n");

    int n;
    printf("Enter number of logical addresses (N):");
    if (scanf("%d", &n) !=1 || n<0){
        fprintf(stderr,"Invaild N.\n");
        return EXIT_FAILURE;
    }
    printf("Enter %d logical addresses, one per line: \n", n);
    for (int i = 0; i<n;i++){
        long logical;
        if(scanf("%ld", &logical) !=1){
            fprintf(stderr,"Invaild logical address input.\n");
            return EXIT_FAILURE;
        }

        if (logical<0){
            printf(" [#%d] Logical: %ld|INVALID(negative address) \n", i, logical);
            continue;
        }

        long page = logical/ PAGE_SIZE;
        long offset = logical % PAGE_SIZE;
        printf(" [#%d] Logical: %ld|Page: %ld|Offset: %ld", i, logical, page, offset);

        //Address out of range for this process
        if (page >= number_pages){
            printf ("|INVALID(Page %ld out of range; valid pages..%d) \n", page, number_pages-1);
            continue;
        }
        int frame = page_table[page];

        if(frame<0){
            printf("|Page: %ld INVALID \n", page);
            continue;
        }

        long physical = (long)frame * PAGE_SIZE + offset;
        printf("|Frame: %d |Physical: %ld\n", frame, physical);

    }
    return EXIT_FAILURE;
}