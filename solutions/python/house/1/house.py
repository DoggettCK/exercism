LINES = [
        'the malt that lay in',
        'the rat that ate',
        'the cat that killed',
        'the dog that worried',
        'the cow with the crumpled horn that tossed',
        'the maiden all forlorn that milked',
        'the man all tattered and torn that kissed',
        'the priest all shaven and shorn that married',
        'the rooster that crowed in the morn that woke',
        'the farmer sowing his corn that kept',
        'the horse and the hound and the horn that belonged to',
        ]

def verse(verse_number):
    if verse_number >= 2:
        lines = LINES[verse_number-2::-1]
    else:
        lines = []

    return ' '.join(["This is"] + lines + ["the house that Jack built."])

def recite(start_verse, end_verse):
    return [verse(verse_number) for verse_number in range(start_verse, end_verse+1)]
