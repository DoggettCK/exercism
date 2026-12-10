def transform(legacy_data):
    return {tile.lower(): score for score, score_list in legacy_data.items() for tile in score_list}
