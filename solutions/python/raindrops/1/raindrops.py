def convert(number):
    pling, plang, plong = map(lambda x: number % x == 0, [3, 5, 7])

    if pling or plang or plong:
        return ''.join(string for string, present in zip(['Pling', 'Plang', 'Plong'], [pling, plang, plong]) if present)

    return str(number)
