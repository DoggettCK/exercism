from re import sub, match

def is_valid(isbn):
    if not match(r'\d-?\d{3}-?\d{5}-?[0-9X]{1}', isbn):
        return False

    check = 0

    cleaned = sub(r'[^0-9X]', '', isbn)

    if len(cleaned) != 10:
        return False

    for i, x in enumerate(list(cleaned)):
        multiplier = 10-i
        if x == 'X':
            check += 10*multiplier
        else:
            check += int(x) * multiplier

    return check % 11 == 0
