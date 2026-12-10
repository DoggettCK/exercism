ALPHABET = set('abcdefghijklmnopqrstuvwxyz')

def is_pangram(sentence):
    return ALPHABET.difference(set(sentence.lower())) == set()
