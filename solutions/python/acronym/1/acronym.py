from re import sub

def abbreviate(words):
    substitutions = [
            (r'[^a-zA-Z\']', ' '),
            (r'\s+', ' ')
            ]

    for pattern, replacement in substitutions:
        words = sub(pattern, replacement, words)

    return ''.join(map(lambda word: word[0], words.split(' '))).upper()
