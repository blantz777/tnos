extern void colorfile __ARGS((const char *filenm, char *colorset));
extern void colorcls __ARGS((void));
extern int colorchange __ARGS((char const *input, char *last));
extern int colorprintf __ARGS((char *escapeflag, char usecolor, const unsigned char *str));
