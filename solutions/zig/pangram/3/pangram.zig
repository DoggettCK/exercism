const std = @import("std");

pub fn isPangram(str: []const u8) bool {
    var seen: u26 = 0;

    for (str) |char| {
        switch (std.ascii.toLower(char)) {
            'a'...'z' => |lower| seen |= @as(u26, 1) << @intCast(lower - 'a'),
            else => {},
        }
    }

    return seen == std.math.maxInt(u26);
}
