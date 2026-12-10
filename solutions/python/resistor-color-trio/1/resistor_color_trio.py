COLORS = {
        'black': 0,
        'brown': 1,
        'red': 2,
        'orange': 3,
        'yellow': 4,
        'green': 5,
        'blue': 6,
        'violet': 7,
        'grey': 8,
        'white': 9
        }

def label(colors):
    first, second, third, *ignore = colors

    zeroes = COLORS[third]
    value = (COLORS[first] * 10 + COLORS[second]) * (10 ** zeroes)

    if zeroes < 3:
        if value > 0 and value % 1000 == 0:
            return f'{value//1000} kiloohms'
        return f'{value} ohms'
    if zeroes < 6:
        return f'{value//1000} kiloohms'
    if zeroes < 9:
        return f'{value//1000000} megaohms'
    return f'{value//1000000000} gigaohms'

