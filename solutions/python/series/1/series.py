def slices(series, length):
    if length < 0:
        raise ValueError('slice length cannot be negative')
    if length == 0:
        raise ValueError('slice length cannot be zero')
    l = len(series)

    if l == 0:
        raise ValueError('series cannot be empty')
    if length > l:
        raise ValueError('slice length cannot be greater than series length')

    slices = [series[i:i+length] for i in range(0, l, 1)]

    return [slice for slice in slices if len(slice) == length]
