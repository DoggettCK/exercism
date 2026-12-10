def fingerprint(word):
    return ''.join(sorted(list(word.lower())))

def find_anagrams(word, candidates):
    fp = fingerprint(word)

    return {candidate for candidate in candidates if fp == fingerprint(candidate) and candidate.lower() != word.lower()}
