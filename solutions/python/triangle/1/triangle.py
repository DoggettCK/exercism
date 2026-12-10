def valid(a, b, c):
    if (0, 0, 0) == (a, b, c):
        return False

    return (a + b) >= c and (b + c) >= a and (a + c) >= b

def equilateral(sides):
    a, b, c = sides
    return valid(a, b, c) and (a == b and b == c)

def isosceles(sides):
    a, b, c = sides
    return valid(a, b, c) and (a == b or b == c or a == c)

def scalene(sides):
    a, b, c = sides
    return valid(a, b, c) and (a != b and b != c and a != c)
