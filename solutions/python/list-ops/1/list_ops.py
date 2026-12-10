def append(list1, list2):
    return list1 + list2

def concat(lists):
    return foldl(lambda acc, x: acc + x, lists, [])

def filter(function, list):
    return [x for x in list if function(x)]

def length(list):
    return sum(1 for x in list)

def map(function, list):
    return [function(x) for x in list]

def foldl(function, list, initial):
    acc = initial
    for item in list:
        acc = function(acc, item)
    return acc

def foldr(function, list, initial):
    acc = initial
    for item in reverse(list):
        acc = function(item, acc)
    return acc

def reverse(list):
    return list[::-1]
