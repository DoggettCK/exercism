from re import match, search

def response(hey_bob):
    has_letters = search(r'[a-zA-Z]', hey_bob) is not None
    yelling = has_letters and (search(r'[a-z]', hey_bob) is None)
    question = hey_bob.strip().endswith('?')
    silent = (hey_bob.strip() == '')

    if silent:
        return 'Fine. Be that way!'

    if question:
        if yelling:
            return 'Calm down, I know what I\'m doing!'
        else:
            return 'Sure.'
    else:
        if yelling:
            return 'Whoa, chill out!'
        else:
            return 'Whatever.'
