from functools import reduce

def sum_of_multiples(limit, multiples):
    multiples = list(filter(lambda x: x > 0, multiples))

    if len(multiples) == 0:
        return 0

    return sum(reduce(lambda acc, num: acc.union(num), [set(range(step, limit, step)) for step in multiples]))
