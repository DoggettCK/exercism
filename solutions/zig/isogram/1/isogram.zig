const std = @import("std");

pub fn isIsogram(str: []const u8) bool {
    var seen: u32 = 0;

    for (str) |char| {
        const lower = std.ascii.toLower(char);

        if (!std.ascii.isAlphabetic(char)) {
            continue;
        }

        const bit = @as(u32, 1) << @intCast(lower - 'a');

        if (seen & bit != 0) {
            return false;
        }

        seen |= bit;
    }

    return true;
}
