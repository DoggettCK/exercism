ALPHABET = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'

def build_row(letter, width):
    index = ALPHABET.find(letter)

    if letter == 'A':
        outer_spaces = ' ' * ((width-1)//2)
        return f"{outer_spaces}A{outer_spaces}"

    inner_width = (2 * index - 1)
    outer_width = (width - inner_width - 2) // 2
    inner_spaces = ' ' * inner_width
    outer_spaces = ' ' * outer_width

    return f"{outer_spaces}{letter}{inner_spaces}{letter}{outer_spaces}"
    
def rows(letter):
    if letter == 'A':
        return ['A']

    index = ALPHABET.find(letter)

    width = index * 2 + 1
    
    first_half = [build_row(c, width) for c in ALPHABET[:index+1]]

    return first_half + first_half[-2::-1]
