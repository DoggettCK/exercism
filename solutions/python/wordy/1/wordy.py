from re import match, sub

VALID = r'^What is ([0-9-]+ (plus|minus|multiplied by|divided by) ){0,}([0-9-]+)\?$'
SUBSTITUTIONS = [
        (r'plus', '+'),
        (r'minus', '-'),
        (r'multiplied by', '*'),
        (r'divided by', '/'),
        (r'^What is ', ''),
        (r'\?$', '')
        ]

def answer(question):
    if match(VALID, question):
        for old, new in SUBSTITUTIONS:
            question = sub(old, new, question)
        
        pieces = question.split(' ')

        while len(pieces) > 1:
            a, op, b, *rest = pieces

            result = perform(op, a, b)

            pieces = [result] + rest

        return int(pieces[0])

    else:
        if question.find("cubed") >= 0:
            raise ValueError('unknown operation')

        if question.startswith('What is'):
            raise ValueError('syntax error')

        raise ValueError('unknown operation')

def perform(op, a, b):
    a, b = int(a), int(b)

    if op == '+':
        return a+b
    elif op == '-':
        return a-b
    elif op == '*':
        return a*b
    elif op == '/':
        return a//b
    else:
        raise ValueError('unknown operation')
