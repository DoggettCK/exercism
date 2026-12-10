def square_root(number):
    guess = number / 2
    error = 0.00001

    while True:
        next_guess = 0.5 * (guess + number / guess)
        if abs(next_guess - guess) <= error:
            return int(next_guess)
        guess = next_guess
