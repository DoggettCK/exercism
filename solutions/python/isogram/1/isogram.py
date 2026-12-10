import re

def is_isogram(string):
    cleaned = re.sub(r'[^a-z]', '', string.lower())
    return len(list(cleaned)) == len(set(cleaned))
