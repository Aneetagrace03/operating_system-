#include <stdio.h>

int main() {
    int n, f, i, j, k, pos, faults = 0, ref[60];

    // 🔹 FIX 1: Take number of pages
    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string: ");
    for(i = 0; i < n; i++)
        scanf("%d", &ref[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    int frame[f];

    for(i = 0; i < f; i++)
        frame[i] = -1;

    for(i = 0; i < n; i++) {
        int found = 0;

        for(j = 0; j < f; j++) {
            if(frame[j] == ref[i]) {
                found = 1;
                break;
            }
        }

        if(!found) {
            int farthest = -1;   // 🔹 FIX 2
            pos = -1;

            for(j = 0; j < f; j++) {
                int next = -1;

                for(k = i + 1; k < n; k++) {
                    if(frame[j] == ref[k]) {
                        next = k;
                        break;
                    }
                }

                if(next == -1) {
                    pos = j;
                    break;
                }

                // 🔹 FIX 3: correct comparison
                if(next > farthest) {
                    farthest = next;
                    pos = j;
                }
            }

            frame[pos] = ref[i];
            faults++;
        }
    }

    printf("Page Faults = %d\n", faults);

    return 0;
} 