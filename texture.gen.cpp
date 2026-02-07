#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Fungsi untuk membuat BMP sederhana dengan warna dan pola kotak
void createBMP(const char* filename, int r, int g, int b) {
    int w = 256;
    int h = 256;
    unsigned char *img = NULL;
    int filesize = 54 + 3*w*h;

    img = (unsigned char *)malloc(3*w*h);
    memset(img, 0, 3*w*h);

    for(int i=0; i<w; i++) {
        for(int j=0; j<h; j++) {
            int x = i;
            int y = (h-1)-j;
            int offset = (x + y*w)*3;
            // Pola kotak sederhana
            if ((i/32 + j/32) % 2 == 0) {
                img[offset]   = b;
                img[offset+1] = g;
                img[offset+2] = r;
            } else {
                img[offset]   = b/2;
                img[offset+1] = g/2;
                img[offset+2] = r/2;
            }
        }
    }

    unsigned char bmpfileheader[14] = {'B','M', 0,0,0,0, 0,0, 0,0, 54,0,0,0};
    unsigned char bmpinfoheader[40] = {40,0,0,0, 0,0,0,0, 0,0,0,0, 1,0,24,0};
    unsigned char bmppad[3] = {0,0,0};

    bmpfileheader[ 2] = (unsigned char)(filesize    );
    bmpfileheader[ 3] = (unsigned char)(filesize>> 8);
    bmpfileheader[ 4] = (unsigned char)(filesize>>16);
    bmpfileheader[ 5] = (unsigned char)(filesize>>24);

    bmpinfoheader[ 4] = (unsigned char)(w    );
    bmpinfoheader[ 5] = (unsigned char)(w>> 8);
    bmpinfoheader[ 6] = (unsigned char)(w>>16);
    bmpinfoheader[ 7] = (unsigned char)(w>>24);
    bmpinfoheader[ 8] = (unsigned char)(h    );
    bmpinfoheader[ 9] = (unsigned char)(h>> 8);
    bmpinfoheader[10] = (unsigned char)(h>>16);
    bmpinfoheader[11] = (unsigned char)(h>>24);

    FILE *f = fopen(filename,"wb");
    if(!f) {
        printf("Gagal membuat file %s\n", filename);
        free(img);
        return;
    }

    fwrite(bmpfileheader,1,14,f);
    fwrite(bmpinfoheader,1,40,f);
    for(int i=0; i<h; i++) {
        fwrite(img + (w*(h-i-1)*3), 3, w, f);
        fwrite(bmppad,1,(4-(w*3)%4)%4,f);
    }
    fclose(f);
    free(img);
    printf("Created %s\n", filename);
}

int main() {
    // Folder "textures" harus ada di folder projek
    createBMP("textures/dindingg.bmp", 200, 200, 150);   // Dinding
    createBMP("textures/lantai.bmp", 139, 69, 19);    // Lantai kayu
    createBMP("textures/tvtable.bmp", 100, 50, 0);    // Meja TV
    createBMP("textures/TV.bmp", 0, 0, 255);    // Layar TV biru
    createBMP("textures/pintu.bmp", 150, 75, 0);    // Pintu coklat
    return 0;
}
