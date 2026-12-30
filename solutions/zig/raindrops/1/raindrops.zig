const std = @import("std");

pub const RaindropSound = struct {
    divisor: u32,
    sound: []const u8,
};

const sounds = [_]RaindropSound{
    .{ .divisor = 3, .sound = "Pling" },
    .{ .divisor = 5, .sound = "Plang" },
    .{ .divisor = 7, .sound = "Plong" },
};

pub fn convert(buffer: []u8, n: u32) []const u8 {
    var len: usize = 0;

    for (sounds) |s| {
        if (n % s.divisor == 0) {
            @memcpy(buffer[len..][0..s.sound.len], s.sound);
            len += s.sound.len;
        }
    }

    if (len == 0) {
        const text = std.mem.print(buffer, "{d}", .{n}) catch unreachable;
        len = text.len;
    }

    return buffer[0..len];
}
