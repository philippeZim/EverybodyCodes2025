#include <stdio.h>
#include <stdlib.h>

char *read_file(const char *file_name) {
    FILE *fp;
    long lSize;
    char *buffer;

    fp = fopen (file_name , "rb" );
    if( !fp ) perror(file_name),exit(1);

    fseek( fp , 0L , SEEK_END);
    lSize = ftell( fp );
    rewind( fp );

    buffer = calloc( 1, lSize+1 );
    if( !buffer ) fclose(fp),fputs("memory alloc fails",stderr),exit(1);

    if( 1!=fread( buffer , lSize, 1 , fp) )
    fclose(fp),free(buffer),fputs("entire read fails",stderr),exit(1);

    fclose(fp);
    return buffer;
}

int main(void) {
    char *text = read_file("everybody_codes_e2025_q01_p1.txt");

    size_t i = 0;
    size_t j = 0;
    size_t k = 0;
    char names[10][32];
    while (text[i] != '\n') {
        if (text[i] == ',') {
            names[j][k] = '\0';
            j++;
            k = 0;
        } else {
            names[j][k++] = text[i];
        }
        i++;
    }
    j+=1;
    i+=2;
    int res = 0;
    int factor = 1;
    while (text[i] != '\0') {
        if (text[i] == 'L') {
            factor = -1;
        } else if (text[i] == 'R') {
            factor = 1;
        } else if (text[i] != ',') {
            int change = res + factor * (text[i] - 48);
            if (change < 0) {
                res = 0;
            } else if (change >= j) {
                res = j - 1;
            } else {
                res = change;
            }
        }
        i++;
    }
    printf("%s\n", names[res]);
    free(text);
}