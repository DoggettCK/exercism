from itertools import cycle
from re import sub, search

class Luhn:
    def __init__(self, card_num):
        self.card_num = card_num

    def valid(self):
        if search(r'[^0-9 ]', self.card_num):
            return False

        card_num = sub(r'[^0-9]', '', self.card_num)

        if len(card_num) <= 1:
            return False

        digits = [int(digit) * mult for digit, mult in zip(reversed(card_num), cycle([1, 2]))]
        
        checksum = sum(x-9 if x > 9 else x for x in digits)

        return checksum % 10 == 0
