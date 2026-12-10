CLOSING_BRACKETS = {k:v for k, v in zip('{[(', '}])')}
OPENING_BRACKETS = {v:k for k, v in CLOSING_BRACKETS.items()}

def is_paired(input_string):
    stack = []

    for char in list(input_string):
        if char in CLOSING_BRACKETS:
            stack.append(CLOSING_BRACKETS[char])
        elif char in OPENING_BRACKETS:
            if len(stack) == 0:
                return False

            if stack[-1] == char:
                stack.pop()
            else:
                return False
        else:
            continue

    return len(stack) == 0
