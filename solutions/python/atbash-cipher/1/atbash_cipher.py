from re import sub

ALPHABET = 'abcdefghijklmnopqrstuvwxyz'
ENCODE = str.maketrans(ALPHABET, ALPHABET[::-1])
DECODE = str.maketrans(ALPHABET[::-1], ALPHABET)

def encode(plain_text):
    encoded = sub(r'[^a-z0-9]', '', plain_text.lower().translate(ENCODE))

    return ' '.join([encoded[i:i+5] for i in range(0, len(encoded), 5)])

def decode(ciphered_text):
    decoded = sub(r' ', '', ciphered_text.lower().translate(DECODE))

    return decoded
