def find(search_list, value, low=0, high=None):
    if high is None:
        high = len(search_list)

    while low < high:
        midpoint = (low + high) // 2
        if search_list[midpoint] < value:
            low = midpoint + 1
        elif search_list[midpoint] > value:
            high = midpoint
        else:
            return midpoint

    raise ValueError("value not in array")
