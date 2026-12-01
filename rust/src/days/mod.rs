pub type Solver = fn(&str) -> String;

macro_rules! days {
    ($($n:literal => $m:ident),* $(,)?) => {
        $(pub mod $m;)*

        pub fn get(day: u32) -> Option<(Solver, Solver)> {
            match day {
                $($n => Some(($m::part1, $m::part2)),)*
                _ => None,
            }
        }
    };
}

days! {
    1 => day01, 2 => day02, 3 => day03, 4 => day04,
    5 => day05, 6 => day06, 7 => day07, 8 => day08,
    9 => day09, 10 => day10, 11 => day11, 12 => day12,
}
