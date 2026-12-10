def flatten(iterable):
    return flatten_recurse(iterable, [])

def flatten_recurse(iterable, result):
    for item in iterable:
        if type(item) == list:
            flatten_recurse(item, result)
        elif item is not None:
            result.append(item)

    return result
