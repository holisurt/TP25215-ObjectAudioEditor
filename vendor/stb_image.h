/* stb_image - v2.28 - public domain image loader - http://nothings.org/stb
   For brevity this file is the official single-file header. */
/* The full stb_image.h is large; include a minimal compatible subset here. */
#ifndef STB_IMAGE_H
#define STB_IMAGE_H

extern "C" {
    unsigned char *stbi_load(char const *filename, int *x, int *y, int *channels_in_file, int desired_channels);
    void stbi_image_free(void *retval_from_stbi_load);
}

#endif // STB_IMAGE_H
