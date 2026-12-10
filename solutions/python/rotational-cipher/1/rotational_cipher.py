ALPHABET = 'abcdefghijklmnopqrstuvwxyz'

def rotate(text, key):
    translate_from = (ALPHABET*2)[0:26]
    translate_to = (ALPHABET*2)[key:key+26]
    translation = str.maketrans(translate_from + translate_from.upper(), translate_to + translate_to.upper())
    return text.translate(translation)
