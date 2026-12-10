use anyhow::Error;

/// While using `&[&str]` to handle flags is convenient for exercise purposes,
/// and resembles the output of [`std::env::args`], in real-world projects it is
/// both more convenient and more idiomatic to contain runtime configuration in
/// a dedicated struct. Therefore, we suggest that you do so in this exercise.
///
/// [`std::env::args`]: https://doc.rust-lang.org/std/env/fn.args.html
#[derive(Debug, Default)]
pub struct Flags {
    prepend_line: bool,
    ignore_case: bool,
    invert_match: bool,
    match_entire_line: bool,
    only_match_filename: bool,
}

impl Flags {
    pub fn new(flags: &[&str]) -> Self {
        let mut f = Self::default();
        for flag in flags {
            match *flag {
                "-n" => f.prepend_line = true,
                "-i" => f.ignore_case = true,
                "-v" => f.invert_match = true,
                "-x" => f.match_entire_line = true,
                "-l" => f.only_match_filename = true,
                _ => {}
            }
        }

        f
    }
}

pub fn grep(pattern: &str, flags: &Flags, files: &[&str]) -> Result<Vec<String>, Error> {
    let pattern = if flags.ignore_case {
        pattern.to_lowercase()
    } else {
        pattern.to_owned()
    };

    let compare = |line: &str| {
        if flags.match_entire_line {
            line == pattern
        } else {
            line.contains(&pattern)
        }
    };

    let is_match = |line: &str| {
        if flags.ignore_case {
            compare(&line.to_lowercase())
        } else {
            compare(line)
        }
    };

    let multiple_files = files.len() > 1;
    let mut results = Vec::new();

    for &file in files {
        let content = std::fs::read_to_string(file)?;
        let mut matches = content
            .lines()
            .enumerate()
            .filter(|(_, line)| is_match(line) != flags.invert_match);

        if flags.only_match_filename {
            if matches.next().is_some() {
                results.push(file.to_string());
            }
            continue;
        }

        results.extend(matches.map(|(i, line)| {
            let n = i + 1;
            match (multiple_files, flags.prepend_line) {
                (true, true) => format!("{}:{}:{}", file, n, line),
                (true, false) => format!("{}:{}", file, line),
                (false, true) => format!("{}:{}", n, line),
                (false, false) => line.to_string(),
            }
        }));
    }

    Ok(results)
}
