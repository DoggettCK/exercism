const std = @import("std");

pub fn isPangram(str: []const u8) bool {
    var seen: u26 = 0;

    for (str) |char| {
        if (!std.ascii.isAlphabetic(char)) {
            continue;
        }

        const shift: u5 = @intCast(std.ascii.toLower(char) - 'a');
        const bit = @as(u26, 1) << shift;

        seen |= bit;
    }

    return seen == std.math.maxInt(u26);
}
