from itertools import groupby
from re import sub

def decode(string):
    return sub(r'(\d+)(\D)', lambda match: match.group(2) * int(match.group(1)), string)

def encode(string):
    chunks = []
    for char, chars in groupby(string):
        length = len(list(chars))
        if length == 1:
            chunks.append(char)
        else:
            chunks.append(f'{length}{char}')
    return ''.join(chunks)
