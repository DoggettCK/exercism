const std = @import("std");

const RaindropSound = struct {
    divisor: u32,
    sound: []const u8,
};

const sounds = [_]RaindropSound{
    .{ .divisor = 3, .sound = "Pling" },
    .{ .divisor = 5, .sound = "Plang" },
    .{ .divisor = 7, .sound = "Plong" },
};

pub fn convert(buffer: []u8, n: u32) []const u8 {
    var writer = std.Io.Writer.fixed(buffer);

    for (sounds) |s| {
        if (n % s.divisor == 0) {
            writer.writeAll(s.sound) catch unreachable;
        }
    }

    if (writer.end == 0) {
        writer.print("{d}", .{n}) catch unreachable;
    }

    return writer.buffered();
}
