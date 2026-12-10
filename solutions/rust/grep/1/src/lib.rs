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
    let single_file = files.len() == 1;
    let mut results = Vec::new();

    let is_match = |line: &str| {
        let line_to_check = if flags.ignore_case {
            line.to_lowercase()
        } else {
            line.to_string()
        };

        let pattern_to_check = if flags.ignore_case {
            pattern.to_lowercase()
        } else {
            pattern.to_string()
        };

        if flags.match_entire_line {
            line_to_check == pattern_to_check
        } else {
            line_to_check.contains(&pattern_to_check)
        }
    };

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
        } else {
            for (line_number, line) in matches {
                let mut result_line = String::new();
                if !single_file {
                    result_line.push_str(&format!("{}:", file));
                }
                if flags.prepend_line {
                    result_line.push_str(&format!("{}:", line_number + 1));
                }
                result_line.push_str(line);
                results.push(result_line);
            }
        }
    }

    Ok(results)
}
