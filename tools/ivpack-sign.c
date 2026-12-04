/* ivpack-sign.c — standalone Ed25519 + BLAKE3 signer/verifier for .ivpack
 * bundles in InvariantFS-registry, sharing WP203 pack_sig.c verbatim. */
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "pack_sig.h"

static int sign_from_env(const char *packdir, const char *var,
                         char *err, size_t errcap)
{
    const char *val = getenv(var);
    char tmpl[] = "/tmp/ivpack-sec.XXXXXX";
    int fd, rc;
    size_t len;
    FILE *f;

    if (!val || !val[0]) {
        snprintf(err, errcap, "env var '%s' is empty or unset", var);
        return -1;
    }
    fd = mkstemp(tmpl);
    if (fd < 0) {
        snprintf(err, errcap, "mkstemp failed: %s", strerror(errno));
        return -1;
    }
    f = fdopen(fd, "wb");
    if (!f) {
        close(fd);
        unlink(tmpl);
        snprintf(err, errcap, "fdopen failed");
        return -1;
    }
    len = strlen(val);
    while (len > 0 && (val[len - 1] == '\r' || val[len - 1] == '\n' ||
                       val[len - 1] == ' ' || val[len - 1] == '\t'))
        len--;
    if (fwrite(val, 1, len, f) != len || fputc('\n', f) == EOF || fclose(f) != 0) {
        unlink(tmpl);
        snprintf(err, errcap, "failed writing temp key file");
        return -1;
    }
    rc = pack_sig_sign_dir(packdir, tmpl, err, errcap);
    unlink(tmpl);
    return rc;
}

int main(int argc, char **argv)
{
    char err[512];

    if (argc < 3) {
        fprintf(stderr,
                "usage: ivpack-sign sign <packdir> <secfile|env:VAR>\n"
                "       ivpack-sign verify <packdir> [keyring_dir]\n");
        return 2;
    }
    if (strcmp(argv[1], "sign") == 0) {
        int rc;
        if (argc != 4) {
            fprintf(stderr, "usage: ivpack-sign sign <packdir> <secfile|env:VAR>\n");
            return 2;
        }
        if (strncmp(argv[3], "env:", 4) == 0)
            rc = sign_from_env(argv[2], argv[3] + 4, err, sizeof err);
        else
            rc = pack_sig_sign_dir(argv[2], argv[3], err, sizeof err);
        if (rc != 0) {
            fprintf(stderr, "ivpack-sign: %s\n", err);
            return 1;
        }
        return 0;
    }
    if (strcmp(argv[1], "verify") == 0) {
        const char *kr = (argc >= 4) ? argv[3] : "";
        pack_sig_status st = pack_sig_verify_dir(argv[2], kr, err, sizeof err);
        if (st == PACK_SIG_OK) {
            printf("sig OK: %s\n", argv[2]);
            return 0;
        }
        if (st == PACK_SIG_UNSIGNED) {
            fprintf(stderr, "sig UNSIGNED: %s\n", err);
            return 1;
        }
        fprintf(stderr, "sig BAD: %s\n", err);
        return 2;
    }
    fprintf(stderr, "ivpack-sign: unknown command '%s'\n", argv[1]);
    return 2;
}
