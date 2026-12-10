from re import match, sub

CONJUGATIONS = [
        (r'^((xr|yt|[aeiou]).*)$', r'\1ay'),
        (r'^(ch|qu|squ|thr|th|sch|rh)(.*)$', r'\2\1ay'),
        (r'^([^aeiou])(.*)$', r'\2\1ay'),
        ]
def conjugate(word):
    for pattern, replacement in CONJUGATIONS:
        if match(pattern, word):
            return sub(pattern, replacement, word)
    return word

def translate(text):
    return ' '.join(map(conjugate, text.split(' ')))
