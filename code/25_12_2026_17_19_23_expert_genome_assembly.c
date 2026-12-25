#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for genome assembly
#define MAX_READS 1000000
#define MAX_READ_LENGTH 500
#define MIN_OVERLAP 20
#define MIN_CONTIG_LENGTH 200
#define MAX_CONTIGS 10000

// Define a struct to represent a DNA read
typedef struct {
    int length;
    char *sequence;
} Read;

// Define a struct to represent a contig (assembled segment)
typedef struct {
    int length;
    char *sequence;
    int start;
    int end;
} Contig;

// Function to compare two reads and determine if they overlap
int is_overlap(Read *read1, Read *read2) {
    for (int i = 0; i < read1->length - MIN_OVERLAP && i < read2->length - MIN_OVERLAP; i++) {
        for (int j = 0; j < MIN_OVERLAP; j++) {
            if (read1->sequence[i + j] != read2->sequence[read2->length - MIN_OVERLAP + j]) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to assemble a contig from overlapping reads
Contig *assemble_contig(Read **reads, int num_reads) {
    Contig *contigs = (Contig *)malloc(sizeof(Contig) * MAX_CONTIGS);
    int contig_id = 0;

    for (int i = 0; i < num_reads; i++) {
        Read *read = reads[i];
        int found_contig = 0;
        for (int j = 0; j < contig_id; j++) {
            if (is_overlap(read, &contigs[j])) {
                // Merge the read into the existing contig
                contigs[j].length += read->length;
                free(read->sequence);
                read->sequence = NULL;
                found_contig = 1;
                break;
            }
        }
        if (!found_contig) {
            // Create a new contig from the read
            contigs[contig_id].length = read->length;
            contigs[contig_id].sequence = (char *)malloc((read->length + 1) * sizeof(char));
            strcpy(contigs[contig_id].sequence, read->sequence);
            contigs[contig_id].start = i;
            contigs[contig_id].end = i;
            contig_id++;
        }
    }

    // Filter out short contigs
    int new_contig_id = 0;
    for (int i = 0; i < contig_id; i++) {
        if (contigs[i].length >= MIN_CONTIG_LENGTH) {
            contigs[new_contig_id++] = contigs[i];
        } else {
            free(contigs[i].sequence);
        }
    }

    // Reallocate memory for the filtered contigs
    Contig *new_contigs = (Contig *)malloc(sizeof(Contig) * new_contig_id);
    memcpy(new_contigs, contigs, sizeof(Contig) * new_contig_id);
    free(contigs);

    return &new_contigs[0];
}

// Function to output the assembled genome
void print_genome(Contig **contigs, int num_contigs) {
    for (int i = 0; i < num_contigs; i++) {
        printf("%s\n", contigs[i]->sequence);
    }
}

int main() {
    // Synthetic data: create a set of DNA reads
    Read *reads[MAX_READS];
    for (int i = 0; i < MAX_READS; i++) {
        reads[i] = (Read *)malloc(sizeof(Read));
        reads[i]->length = rand() % MAX_READ_LENGTH + 1;
        reads[i]->sequence = (char *)malloc((reads[i]->length + 1) * sizeof(char));
        for (int j = 0; j < reads[i]->length; j++) {
            reads[i]->sequence[j] = 'A' + rand() % 4;
        }
        reads[i]->sequence[reads[i]->length] = '\0';
    }

    // Assemble the genome from the reads
    Contig *contigs = assemble_contig(reads, MAX_READS);

    // Print the assembled genome
    print_genome(contigs, contig_id);

    // Free memory
    for (int i = 0; i < MAX_READS; i++) {
        free(reads[i]->sequence);
        free(reads[i]);
    }
    free(contigs->sequence);
    return 0;
}