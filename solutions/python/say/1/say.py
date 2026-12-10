SUFFIXES = [None, 'thousand', 'million', 'billion', 'trillion', 'quadrillion']
SUFFIX_MAP = {k:v for k, v in zip(SUFFIXES, SUFFIXES[1:])}
UNDER_TWENTY = ['', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine', 'ten',
                'eleven', 'twelve', 'thirteen', 'fourteen', 'fifteen', 'sixteen', 'seventeen', 'eighteen', 'nineteen']
UNDER_HUNDRED_BY_TENS = ['', 'ten', 'twenty', 'thirty', 'forty', 'fifty', 'sixty', 'seventy', 'eighty', 'ninety']

def say_under_100(number):
    if number < 20:
        return UNDER_TWENTY[number]

    word = UNDER_HUNDRED_BY_TENS[number // 10]
    last_digit = number % 10

    if last_digit > 0:
        word = '-'.join([word, UNDER_TWENTY[last_digit]])

    return word

def say_under_1000(number):
    if number < 100:
        return say_under_100(number)
    return ' '.join([say_under_100(number // 100), 'hundred', say_under_100(number % 100)])

def say(number, suffix=None):
    if suffix is None:
        if number < 0:
            raise ValueError('input out of range')
        if number > 999999999999:
            raise ValueError('input out of range')
        if number == 0:
            return 'zero'

    if number == 0:
        return ''

    prefix = say(number // 1000, SUFFIX_MAP[suffix])
    
    under_1k = number % 1000

    if under_1k == 0:
        return prefix

    return ' '.join([prefix, say_under_1000(under_1k), suffix or '']).strip()
