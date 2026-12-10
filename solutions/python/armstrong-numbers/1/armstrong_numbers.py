from math import ceil, log10

def is_armstrong_number(number):
    if number == 0:
        return True

    digit_count = ceil(log10(number))
    return number == sum(int(c) ** digit_count for c in list(str(number)))
