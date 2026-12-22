/**
 * @file prog.c
 * @brief Number guessing game with optional Roman numeral mode.
 *
 * The program picks a number from 1 to 100 and tries to guess it by
 * asking yes/no questions. With the @c -r option it displays and
 * accepts Roman numerals instead of Arabic ones.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <libintl.h>
#include <argp.h>
#include <config.h>

#define _(STRING) gettext(STRING)
#define N_(STRING) (STRING)

/**
 * @brief Program version string shown by @c --version.
 */
const char *argp_program_version = PACKAGE " " VERSION;

/**
 * @brief Bug-report address shown by @c --help.
 */
const char *argp_program_bug_address = "<nrodicova@gmail.com>";

/**
 * @brief One-line description used by argp in @c --help output.
 */
static char doc[] =
    N_("Number guessing game. Pick a number from 1 to 100 and the program "
       "will try to guess it by asking yes/no questions.");

/**
 * @brief Positional argument description (none).
 */
static char args_doc[] = "";

/**
 * @brief Command-line options understood by the program.
 */
static struct argp_option options[] = {
    {"roman", 'r', 0, 0, N_("Use Roman numerals (1-100)")},
    {0}
};

/**
 * @brief Parsed command-line arguments.
 */
struct arguments {
    int roman; /**< Non-zero if Roman numeral mode is enabled. */
};

/**
 * @brief Parse a single command-line option.
 */
static error_t parse_opt(int key, char *arg, struct argp_state *state)
{
    struct arguments *arguments = state->input;
    (void)arg;
    switch (key) {
    case 'r':
        arguments->roman = 1;
        break;
    default:
        return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

/**
 * @brief Argp parser definition.
 *
 * The 7th field (argp_domain) is set to PACKAGE so that argp translates
 * its help text using our "magic" gettext catalog.
 */
static struct argp argp = {
    options, parse_opt, args_doc, doc,
    NULL, NULL, PACKAGE
};

/**
 * @brief Convert a Roman numeral string to an integer.
 */
static int roman_to_int(const char *s)
{
    static const struct { const char *sym; int val; } table[] = {
        {"M", 1000}, {"CM", 900}, {"D", 500}, {"CD", 400},
        {"C", 100},  {"XC", 90},  {"L", 50},  {"XL", 40},
        {"X", 10},   {"IX", 9},   {"V", 5},   {"IV", 4},
        {"I", 1}
    };
    int result = 0;
    while (*s) {
        int matched = 0;
        for (size_t i = 0; i < sizeof(table)/sizeof(table[0]); i++) {
            size_t len = strlen(table[i].sym);
            if (strncmp(s, table[i].sym, len) == 0) {
                result += table[i].val;
                s += len;
                matched = 1;
                break;
            }
        }
        if (!matched)
            return 0;
    }
    return result;
}

/**
 * @brief Convert an integer to a Roman numeral string.
 */
static void int_to_roman(int n, char *buf, size_t bufsz)
{
    static const struct { const char *sym; int val; } table[] = {
        {"M", 1000}, {"CM", 900}, {"D", 500}, {"CD", 400},
        {"C", 100},  {"XC", 90},  {"L", 50},  {"XL", 40},
        {"X", 10},   {"IX", 9},   {"V", 5},   {"IV", 4},
        {"I", 1}
    };
    size_t pos = 0;
    if (bufsz == 0)
        return;
    buf[0] = '\0';
    if (n <= 0 || n >= 4000)
        return;
    for (size_t i = 0; i < sizeof(table)/sizeof(table[0]); i++) {
        while (n >= table[i].val) {
            size_t len = strlen(table[i].sym);
            if (pos + len >= bufsz)
                return;
            memcpy(buf + pos, table[i].sym, len);
            pos += len;
            buf[pos] = '\0';
            n -= table[i].val;
        }
    }
}

/**
 * @brief Print the guessed number, in Arabic or Roman form.
 */
static void print_number(int n, int roman)
{
    if (roman) {
        char buf[64];
        int_to_roman(n, buf, sizeof buf);
        printf(_("Your number: %s\n"), buf);
    } else {
        printf(_("Your number: %d\n"), n);
    }
}

/**
 * @brief Program entry point.
 */
int main(int argc, char **argv)
{
    setlocale(LC_ALL, "");
    bindtextdomain(PACKAGE, LOCALEDIR);
    textdomain(PACKAGE);

    struct arguments arguments = {0};
    argp_parse(&argp, argc, argv, 0, 0, &arguments);

    char *s = NULL;
    size_t n = 0;
    printf(_("Pick a number from 1 to 100\n"));
    int a = 1;
    int b = 100;
    while (1) {
        int c = (a + b) / 2;
        if (arguments.roman) {
            char rc[64];
            int_to_roman(c, rc, sizeof rc);
            printf(_("This number is greater than %s?\n"), rc);
        } else {
            printf(_("This number is greater than %d?\n"), c);
        }
        if (getline(&s, &n, stdin) == -1) {
            fprintf(stderr, _("Error!\n"));
            if (feof(stdin)) {
                clearerr(stdin);
                continue;
            } else
                break;
        }
        if (strcmp(s, _("Yes\n")) == 0) {
            if ((b - a == 1) || (b - c == 1)) {
                print_number(b, arguments.roman);
                break;
            }
            a = c;
        }
        else if (strcmp(s, _("No\n")) == 0) {
            if (b - a == 1) {
                print_number(a, arguments.roman);
                break;
            }
            b = c;
        }
        else {
            fprintf(stderr, _("Error!\n"));
        }
        if (a == b) {
            print_number(a, arguments.roman);
            break;
        }
    }
    free(s);
    return 0;
}
