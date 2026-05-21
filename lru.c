#include <stdio.h>

int main() {
    int frames, pages, i, j, k;
    int hit = 0, fault = 0;

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    printf("Enter number of pages: ");
    scanf("%d", &pages);

    int ref[pages], frame[frames], time[frames];
    int counter = 0, pos, min;

    printf("Enter reference string:\n");
    for(i = 0; i < pages; i++) {
        scanf("%d", &ref[i]);
    }

    // Initialize frames and time
    for(i = 0; i < frames; i++) {
        frame[i] = -1;
        time[i] = 0;
    }

    for(i = 0; i < pages; i++) {
        int found = 0;

        // Check for HIT
        for(j = 0; j < frames; j++) {
            if(frame[j] == ref[i]) {
                counter++;
                time[j] = counter;   // update recent use
                found = 1;
                hit++;
                break;
            }
        }

        // If PAGE FAULT
        if(found == 0) {
            // Check for empty frame
            int placed = 0;
            for(j = 0; j < frames; j++) {
                if(frame[j] == -1) {
                    counter++;
                    frame[j] = ref[i];
                    time[j] = counter;
                    placed = 1;
                    break;
                }
            }

            // If no empty frame → replace LRU
            if(!placed) {
                min = time[0];
                pos = 0;

                for(j = 1; j < frames; j++) {
                    if(time[j] < min) {
                        min = time[j];
                        pos = j;
                    }
                }

                counter++;
                frame[pos] = ref[i];
                time[pos] = counter;
            }

            fault++;
        }

        // Display frames
        printf("\nFrames: ");
        for(k = 0; k < frames; k++) {
            if(frame[k] != -1)
                printf("%d ", frame[k]);
            else
                printf("- ");
        }
    }

    printf("\n\nTotal Page Hits: %d", hit);
    printf("\nTotal Page Faults: %d\n", fault);

    return 0;
}