use std::collections::HashMap;

pub struct Team {
    name: String,
    wins: u32,
    draws: u32,
    losses: u32,
}

impl Team {
    pub fn new(name: &str) -> Self {
        Team {
            name: name.to_string(),
            wins: 0,
            draws: 0,
            losses: 0,
        }
    }

    pub fn record_win(&mut self) {
        self.wins += 1;
    }

    pub fn record_draw(&mut self) {
        self.draws += 1;
    }

    pub fn record_loss(&mut self) {
        self.losses += 1;
    }

    pub fn matches_played(&self) -> u32 {
        self.wins + self.draws + self.losses
    }

    pub fn points(&self) -> u32 {
        (self.wins * 3) + (self.draws)
    }
}

type RecordResult = fn(&mut Team);

#[derive(Default)]
pub struct Tournament {
    teams: HashMap<String, Team>,
}

impl Tournament {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn record_match(&mut self, team1: &str, team2: &str, result: &str) {
        let (update1, update2): (RecordResult, RecordResult) = match result {
            "win" => (Team::record_win, Team::record_loss),
            "loss" => (Team::record_loss, Team::record_win),
            "draw" => (Team::record_draw, Team::record_draw),
            _ => panic!("Invalid match result"),
        };
        update1(self.team_mut(team1));
        update2(self.team_mut(team2));
    }

    fn team_mut(&mut self, name: &str) -> &mut Team {
        self.teams
            .entry(name.to_string())
            .or_insert_with(|| Team::new(name))
    }

    pub fn tally(&self) -> String {
        let mut teams: Vec<&Team> = self.teams.values().collect();
        teams.sort_by(|a, b| b.points().cmp(&a.points()).then(a.name.cmp(&b.name)));

        let mut output = String::from("Team                           | MP |  W |  D |  L |  P\n");
        for team in teams {
            output.push_str(&format!(
                "{:<30} | {:>2} | {:>2} | {:>2} | {:>2} | {:>2}\n",
                team.name,
                team.matches_played(),
                team.wins,
                team.draws,
                team.losses,
                team.points()
            ));
        }
        output.trim_end().to_string()
    }
}

pub fn tally(match_results: &str) -> String {
    let mut tournament = Tournament::new();

    for line in match_results.lines() {
        let parts: Vec<&str> = line.split(';').collect();
        if parts.len() == 3 {
            let team1 = parts[0];
            let team2 = parts[1];
            let result = parts[2];
            tournament.record_match(team1, team2, result);
        }
    }

    tournament.tally()
}
