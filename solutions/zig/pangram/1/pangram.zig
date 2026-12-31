const std = @import("std");

pub fn isPangram(str: []const u8) bool {
    var seen: u32 = 0;

    for (str) |char| {
        if (!std.ascii.isAlphabetic(char)) {
            continue;
        }

        const shift: u5 = @intCast(std.ascii.toLower(char) - 'a');
        const bit = @as(u32, 1) << shift;

        seen |= bit;
    }

    const all_set = (@as(u32, 1) << 26) - 1;
    return seen == all_set;
}
