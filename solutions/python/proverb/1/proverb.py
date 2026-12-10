def proverb(*input_data, qualifier=None):
    lines = [f'For want of a {one} the {two} was lost.' for one, two in zip(input_data, input_data[1:])]

    if any(input_data):
        if qualifier is None:
            lines.append(f'And all for the want of a {input_data[0]}.')
        else:
            lines.append(f'And all for the want of a {qualifier} {input_data[0]}.')

    return lines
