from re import sub

DAYS = [
        ('first', 'and a Partridge in a Pear Tree'),
        ('second', 'two Turtle Doves'),
        ('third', 'three French Hens'),
        ('fourth', 'four Calling Birds'),
        ('fifth', 'five Gold Rings'),
        ('sixth', 'six Geese-a-Laying'),
        ('seventh', 'seven Swans-a-Swimming'),
        ('eighth', 'eight Maids-a-Milking'),
        ('ninth', 'nine Ladies Dancing'),
        ('tenth', 'ten Lords-a-Leaping'),
        ('eleventh', 'eleven Pipers Piping'),
        ('twelfth', 'twelve Drummers Drumming')
        ]

def gifts(number):
    gift_list = ', '.join([gift for (_, gift), _ in list(zip(DAYS, range(number)))[::-1]])

    if number == 1:
        return sub(r'and ', '', gift_list)
    return gift_list

def verse(number):
    day, _ = DAYS[number - 1]
    gift_list = gifts(number)

    return f'On the {day} day of Christmas my true love gave to me: {gift_list}.'

def recite(start_verse, end_verse):
    return [verse(num) for num in range(start_verse, end_verse + 1)]
