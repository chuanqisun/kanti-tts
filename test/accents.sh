#!/bin/sh
# Both UTF-8 spellings should sound like the dictionary spelling.
set -eu
dir=$(mktemp -d)
trap 'rm -f "$dir/plain.wav" "$dir/marked.wav"; rmdir "$dir"' EXIT

check() {
    ./kanti "$1" "$dir/plain.wav" >/dev/null
    shift
    for text in "$@"; do
        ./kanti "$text" "$dir/marked.wav" >/dev/null
        cmp "$dir/plain.wav" "$dir/marked.wav" || { echo "Mismatch for $text" >&2; exit 1; }
    done
}

# The last argument uses combining marks (U+0301 and U+0308).
check "The cafe is open." "The café is open." "$(printf 'The cafe\314\201 is open.')"
check "A naive approach." "A naïve approach." "$(printf 'A nai\314\210ve approach.')"
check "I like Beyonce." "I like Beyoncé." "$(printf 'I like Beyonce\314\201.')"
check "The eclair." "The éclair." "$(printf 'The e\314\201clair.')"
check "D'Avila." "D'Ávila." "$(printf "D'A\314\201vila.")"
