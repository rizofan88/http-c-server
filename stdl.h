
#define TRUE 1
#define FALSE 0

typedef struct StringView {
    char *data;
    size_t count;
} StringView;

typedef char bool;

/* c string functions */
size_t s_strlen(char *string);
void s_print_chars(char *string, char mode);
size_t s_get_word_count_by_delimiter(char *string, char del);
char (*s_split(char *string, char del))[100];
int s_ends_with(char *string, char *end);
void s_strcopy(char *des, char *orig, size_t n_bytes);

/* string view functions */
StringView s_sv(char *cstring);
char *s_sv_to_cstring(StringView *sv);
void s_sv_chop_left(StringView *sv, size_t n);
void s_sv_chop_right(StringView *sv, size_t n);
void s_sv_trim_by_delimiter(StringView *sv, char del);
void s_sv_trim_left(StringView *sv);
void s_sv_trim_right(StringView *sv);
void s_sv_trim_all(StringView *sv);
void s_sv_trim_left_by_delimiter(StringView *sv, char del);
void s_sv_trim_right_by_delimiter(StringView *sv, char del);
void s_sv_trim_all_by_delimiter(StringView *sv, char del);
StringView s_sv_split_by_delimiter(StringView *sv, char del);
size_t s_sv_get_word_count(StringView *sv);
bool s_sv_ends_with(StringView *sv, char *end);
bool s_sv_cmp(StringView *a, StringView *b);
bool s_sv_contains(StringView *sv, char c);
