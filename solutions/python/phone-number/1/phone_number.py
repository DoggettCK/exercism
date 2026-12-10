from re import search, sub

class PhoneNumber:
    def __init__(self, number):
        number = sub(r'[^a-z@:!0-9]', '', number.lower())

        if search(r'[a-z]', number) is not None:
            raise ValueError('letters not permitted')

        if search(r'[@:!]', number) is not None:
            raise ValueError('punctuations not permitted')

        length = len(number)

        if length < 10:
            raise ValueError('must not be fewer than 10 digits')

        if length > 11:
            raise ValueError('must not be greater than 11 digits')

        if length == 11:
            if number.startswith('1'):
                number = number[1:]
            else:
                raise ValueError('11 digits must start with 1')
            
        self.number = number
        self.area_code = number[:3]
        exchange = number[3:6]

        if self.area_code.startswith('0'):
            raise ValueError('area code cannot start with zero')

        if self.area_code.startswith('1'):
            raise ValueError('area code cannot start with one')

        if exchange.startswith('0'):
            raise ValueError('exchange code cannot start with zero')

        if exchange.startswith('1'):
            raise ValueError('exchange code cannot start with one')

    def pretty(self):
        return f'({self.area_code})-{self.number[3:6]}-{self.number[6:]}'

