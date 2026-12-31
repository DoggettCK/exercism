const std = @import("std");

pub fn isIsogram(str: []const u8) bool {
    var seen: u32 = 0;

    for (str) |char| {
        if (!std.ascii.isAlphabetic(char)) {
            continue;
        }

        const shift: u5 = @intCast(std.ascii.toLower(char) - 'a');
        const bit = @as(u32, 1) << shift;

        if (seen & bit != 0) {
            return false;
        }

        seen |= bit;
    }

    return true;
}
