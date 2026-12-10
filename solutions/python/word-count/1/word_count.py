from collections import defaultdict
from re import sub

SUBSTITUTIONS = [
        (r'[^a-z0-9\'\s]', ' '),
        (r'^\'|\'$', ''),
        ]

def clean_word(word):
    for pattern, replacement in SUBSTITUTIONS:
        while True:
            previous = word
            word = sub(pattern, replacement, word).strip()
            if previous == word:
                break
    return word

def count_words(sentence):
    count = defaultdict(int)

    for word in sub(r'[^a-z0-9\'\s]+', ' ', sentence.lower()).split():
        cleaned_word = clean_word(word)
        if len(cleaned_word) > 0:
            count[cleaned_word] += 1

    return count
