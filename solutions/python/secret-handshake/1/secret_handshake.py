COMMAND_MAP = [(1, 'wink'), (2, 'double blink'), (4, 'close your eyes'), (8, 'jump')]

def commands(binary_str):
    int_commands = int(binary_str, 2)

    commands = [cmd for flag, cmd in COMMAND_MAP if flag & int_commands == flag]

    if int_commands & 16 == 16:
        return list(reversed(commands))
    else:
        return commands
