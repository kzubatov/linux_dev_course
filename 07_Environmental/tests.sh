#!/bin/sh

set -eu

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

check()
{
    printf '%-40s' "$1"
    shift

    if "$@"; then
        printf '\033[32mPASS\033[0m\n'
    else
        printf '\033[31mFAIL\033[0m\n'
        exit 1
    fi
}

printf 'HelloWorld' > "$tmp/input.txt"

md5=$(md5sum "$tmp/input.txt" | cut -d' ' -f1)
sha1=$(sha1sum "$tmp/input.txt" | cut -d' ' -f1)

#md5_base64=$(printf '%s' "$md5" | xxd -r -p | base64)
#sha1_base64=$(printf '%s' "$sha1" | xxd -r -p | base64)
md5_base64=$(echo "aOEJ8PQMpyoV4FzCJ4b45g==")
sha1_base64=$(echo "24rBwlnridShMbJTus/KXzGdVPI=")

# Hashing files
check "MD5 file" \
    test "$(echo "MD5 $tmp/input.txt" | ./rhasher)" = "$md5"

check "SHA1 file" \
    test "$(echo "SHA1 $tmp/input.txt" | ./rhasher)" = "$sha1"

# Hashing strings
check "MD5 string" \
    test "$(echo 'MD5 "HelloWorld' | ./rhasher)" = "$md5"

check "SHA1 string" \
    test "$(echo 'SHA1 "HelloWorld' | ./rhasher)" = "$sha1"

# Base64
check "MD5 Base64" \
    test "$(echo 'md5 "HelloWorld' | ./rhasher)" = "$md5_base64"

check "SHA1 Base64" \
    test "$(echo 'sha1 "HelloWorld' | ./rhasher)" = "$sha1_base64"

# Empty input
check "Empty input" \
    test -z "$(echo '' | ./rhasher)"

# Invalid input
check_invalid()
{
    printf '%s\nMD5 "HelloWorld\n' "$1" |
        ./rhasher > "$tmp/out" 2> "$tmp/err" &&
    test -s "$tmp/err" &&
    test "$(cat "$tmp/out")" = "$md5"
}

check "Unknown hash method" \
    check_invalid 'unknown "abc'

check "MD5 without argument" \
    check_invalid 'MD5'

check "SHA1 without argument" \
    check_invalid 'SHA1'

check "Multiple hash methods" \
    check_invalid 'md5;sha1 "abc'

check "Partial hash method name" \
    check_invalid 'ha1 "abc'

check "Nonexistent file" \
    check_invalid "MD5 $tmp/nonexistent"
