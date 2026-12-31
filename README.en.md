<img src="docs/readme/banner_en.jpg" width="100%" alt="ai-prison-break, Prison Break Lab: raccoons and penguins learn from each other. Solo personal project, Dec 2026, built with an AI coding tool (Claude). 0.3 to 100 days (days with an escape out of 100 in Iron Fortress, before and after the first practice), 99 to 0 days (Crumb Jail's first prisoner against a guard who has learned five times), 18 tests pass (node --test, 2026-12-31). On the right, a prison floor plan with a raccoon prisoner and a penguin guard">

<div align="center">

![JavaScript](https://img.shields.io/badge/JavaScript-no_external_libraries-F7DF1E?logo=javascript&logoColor=black) ![C](https://img.shields.io/badge/C-rules_·_neural_net_·_PPO-A8B9CC?logo=c&logoColor=black) ![WebAssembly](https://img.shields.io/badge/WebAssembly-learns_in_the_browser-654FF0?logo=webassembly&logoColor=white) ![Canvas](https://img.shields.io/badge/Canvas-2D-E34F26?logo=html5&logoColor=white) ![Node.js](https://img.shields.io/badge/Node.js-built--in_test_runner-339933?logo=nodedotjs&logoColor=white) ![GitHub Pages](https://img.shields.io/badge/GitHub_Pages-deployed-222222?logo=github&logoColor=white)

**Play it → [moriochoradio.github.io/ai-prison-break](https://moriochoradio.github.io/ai-prison-break/)** (UI in Korean)

[한국어](README.md) | **English**

</div>

> [!IMPORTANT]
> A solo personal project built with an AI coding tool (Claude). What I did and what AI did are listed [below](#work-split-with-ai). Prisoners and guards learn tricks and countermeasures by practice, but the scores, the training method and the list of possible actions were set in advance. No outside AI service is used.

## At a glance

<table>
<tr><th width="130" align="left">Intent</th><td>A game for watching raccoon prisoners find a prison's gaps and penguin guards learn to close them, each changing its moves in response to the other</td></tr>
<tr><th align="left">Period · Team</th><td>Dec 30 – 31, 2026 · solo (10 commits before this cleanup)</td></tr>
<tr><th align="left">Stack</th><td>JavaScript (no external libraries) · reinforcement learning (PPO) hand-written in C, compiled to WebAssembly · Canvas 2D · web workers · Node.js built-in test runner · GitHub Pages</td></tr>
<tr><th align="left">My role</th><td><b>Picked this game from the candidates AI proposed, created the public repository, turned on GitHub Pages to deploy it</b></td></tr>
<tr><th align="left">Key results</th><td>In Iron Fortress, the hardest prison, days with an escape rose <b>from 0.3 to 100</b> out of 100 (prisoners alone practiced 2,500 days, average of three runs)<br>The first prisoner of Crumb Jail gets out on 99 days against the first guard, but on <b>0 days against a guard who has learned five times</b> (average of three runs)<br><b>18 rule and learning tests pass</b>, and re-running the measurements for all six prisons gave the recorded values (2026-12-31)</td></tr>
</table>

<p align="center"><a href="#1-why-i-built-it">Why I built it</a> · <a href="#2-what-it-does">What it does</a> · <a href="#3-how-i-built-it">How I built it</a> · <a href="#4-results-and-limits">Results and limits</a> · <a href="#5-review">Review</a> · <a href="#code-and-running-it">Code and running it</a></p>

## 1. Why I built it

This game shows what prisoners and guards discover against each other when they are given only the properties of objects and no written tricks.

| Problem | Today | This project |
|---|---|---|
| **Preset&nbsp;tricks** | Solutions in an escape game are usually planned by its maker | Only properties exist, such as soap being slippery and cookies distracting dogs. Prisoners find the order that links them |
| **One&nbsp;side&nbsp;learns** | If the opponent never changes, one trick works forever | When prisoners escape often, it becomes the guards' turn to learn. Once blocked, prisoners must find another way |
| **Showing&nbsp;it** | Reinforcement learning often leaves only graphs, so what was learned is hard to see | Successful days are replayed as films, with needless steps removed and the rest written in plain words |

## 2. What it does

Press "연습 시작" (start practice) and prisoners who know nothing try to escape once a day. A day is 480 in-game seconds, and all practice runs inside the viewer's browser. A caught prisoner just goes back to the cell; nobody gets hurt.

<img src="docs/readme/screens_en.jpg" width="100%" alt="Three game pictures (UI in Korean). 1 The watch screen of the deployed page (2026-12-31): Crumb Jail, day 0, start-practice button. 2 Three moments of a film: a recorded day, day 1,867 at Woof Penitentiary, soap placed at a door, the key taken from the belt of a guard who slipped, and the escape. 3 Floor plans of the six built-in prisons: Crumb Jail, Laundry Prison, Too Many Eyes, Woof Penitentiary, Two Facing Cells, Iron Fortress">

<p align="center"><sub>Picture 1 is a capture of the deployed page; 2 and 3 were made with the game's drawing code. The "about 15 days" in picture 1 comes from only 200 days lived when the page opens, so it differs from the table below, measured over 1,000 days.</sub></p>

| User | What they can do |
|---|---|
| **Someone watching** | Follow practice and news of new tricks, and rewind successful days as films. Put old prisoners against recent guards to see whether tricks go stale |
| **Someone building** | Place walls, doors, cameras, dogs and guards within a budget of 420. A checker spots prisons with no way out or already open. Measure how many days it holds and send it as a link |
| **Someone collecting** | The oddest escapes hang on the wall as posters. Records stay only in that browser |

<details>
<summary><b>Properties of objects</b></summary>

A **spoon** digs through old walls and unscrews vents. **Soap** makes anyone who steps on it slip, and a **cookie** distracts a dog, which befriends the prisoner who gave it. A **blanket** makes a fake sleeper or covers a camera. A **guard uniform** opens electronic doors and lowers suspicion, but dogs are not fooled. The **radio, fire alarm and fuse box** draw guards with sound, open doors and turn off the lights. **Crates, laundry carts and friends** can be stood on to climb the fence, and a cart can also hide a prisoner.

</details>

## 3. How I built it

The rules and neural network are one set of C files (`core/`), running as WebAssembly in the browser. No machine learning library is used.

```mermaid
flowchart LR
    R[Picked from candidates<br/>repository created] --> A[Prison plan<br/>six built in · your own]
    A --> B[Live one day<br/>score possible actions, pick one]
    B --> C[Prisoners' turn<br/>1 point for getting out]
    C -->|escaping often| D[Guards' turn<br/>lose 1 point per breakout]
    D -->|blocking well| C
    C --> E[Film<br/>needless steps removed]
    D --> T[Measurements and tests<br/>docs · tests]
    E --> P[Deploy<br/>GitHub Pages]
    classDef mine fill:#FFFFFF,stroke:#C8322B,stroke-width:3px,color:#C8322B
    classDef plain fill:#FFFFFF,stroke:#9AA0A8,stroke-width:1px,color:#2B3038
    class R,P mine
    class A,B,C,D,E,T plain
```

<p align="center"><sub>Thick red border = steps I did · gray = parts made with the AI coding tool (Claude)</sub></p>

The learning method is **reinforcement learning (PPO)**. A neural network (one for prisoners and one for guards, 39,073 numbers each) holds know-how that works in any prison, and a table holds memory that works only in that prison. No pre-trained brain is included, so every run learns from scratch. Still, they do not learn everything on their own. Path finding, the list of possible actions and the guards' chase are given from the start. While escapes are rare, prisoners rehearse their successful days; once they get out steadily, new situations earn a small score starting at 0.05. A friend's escape is worth 0.5, a guard earns 0.05 for a catch, and for the first 384 days of a new turn only the sense of how well things are going is relearned.

### Work split with AI

| | Work |
|---|---|
| **AI&nbsp;coding&nbsp;tool** | Proposed game candidates, designed the rules and prisons, wrote the C and screen code, the reinforcement learning, measurements, automated tests, pictures and docs, and did this README cleanup. All 10 commits carry a Claude co-author line |
| **Me** | Picked this game from the candidates AI proposed, created the public repository, turned on GitHub Pages to deploy it |

<table>
<tr><th width="90" align="left">Situation</th><td>When prisoners kept rehearsing successful days without end, those in Crumb Jail repeated old successes even after guards had closed the way, and hardly got out from round 2 on.</td></tr>
<tr><th align="left">Action</th><td>Rehearsal now stops once they get out about one day in five. Right after a turn changes, behavior is left alone and the sense of how well things are going is corrected first.</td></tr>
<tr><th align="left">Result</th><td>After the second practice in Crumb Jail, days with an escape were <b>33 · 53 · 41</b> in the three runs. Without correcting that sense first, they were 31 · 12 · 2. After the third practice, some runs did better without it, so it is not always a gain.</td></tr>
</table>

## 4. Results and limits

The numbers are **days out of 100 on which at least one prisoner got out**. Each prison was trained from scratch three times and averaged. One turn is 2,500 days, and counting was done over 400 days with learning stopped (1,000 days for new prisoners).

| Prison | New prisoner | After first practice | After guards learn | First prisoner vs a guard who learned five times |
|---|---:|---:|---:|---:|
| Crumb Jail | 9 | **99** | 2 | 0 |
| Laundry Prison | 5 | **98** | 42 | 31 |
| Too Many Eyes | 0.2 | **52** | 17 | 8 |
| Woof Penitentiary | 10 | **94** | 62 | 36 |
| Two Facing Cells | 10 | **94** | 13 | 15 |
| Iron Fortress | 0.3 | **100** | 19 | 11 |

Tricks go stale, and sometimes prisoners change their way out. In Two Facing Cells prisoners in all three runs mostly hid in the laundry cart after the first practice; after five practices the most used ways had split into fence, key and laundry cart. In 994 prisons the checker called inescapable, no new prisoner got out in 120 days each. **18 automated tests pass** (Node 22, 2026-12-31); the 5 page tests need installed packages and were not run in this cleanup.

> [!WARNING]
> **Limits** — Values counted over 400 days shift by about ±5 by luck. This is less an endless race to get smarter than hide-and-seek, where a blocked side changes its way, and the most used way out of Iron Fortress stayed the hole in the wall to the end. Steps left in a film mean only that removing any one of them fails that day, not that each one caused the escape. Results in prisons built by people and speed on real phones have not been measured.

## 5. Review

Failed attempts (giving curiosity points from the start, giving large ones, forgetting half of a habit) are kept in the [measurements](docs/results.md) along with what worked. How much rehearsal and curiosity points helped was also measured by removing each one. **If I did it again**, I would first measure results in prisons built by people and speed on real phones.

## Code and running it

| Location | Contents |
|---|---|
| [`core/`](core) | Rules (`jail.h`), brain and PPO (`brain.h`), prison checker (`check.h`). `src/core.js` is the WebAssembly built from them |
| [`src/`](src) | Built-in prisons (`maps.js`), practice and films (`lab.js`), text (`story.js`), drawing (`draw.js`), prison builder (`build.js`) |
| [`tools/`](tools) · [`tests/`](tests) | Measuring and building · 13 rule tests, 5 learning tests, 5 page tests |

```bash
git clone https://github.com/MoriochoRadio/ai-prison-break.git && cd ai-prison-break
npm test                                    # 18 tests that need no install
npm install && npm run test:page            # 5 page tests (installs jsdom, @napi-rs/canvas)
node tools/measure.cjs map=laundry seed=1   # measure the table above again
```

To play, just open `index.html`. There is nothing to install or build and no login.

## More

| Document | Contents |
|---|---|
| [Measurements](docs/results.md) | Full tables for every round, how much each help mattered, failed attempts, what was not checked (in Korean) |
| [Development&nbsp;guide](docs/development.md) | File structure, drawing prisons, adding objects, measuring again (in Korean) |
| [Previous&nbsp;README](docs/프로젝트_기록.md) | The entire README before the 2026-12-31 cleanup (in Korean) |

<sub>No external data · fonts Gasoek One and Pretendard (SIL OFL 1.1) · code [MIT License](LICENSE) · third-party items [THIRD_PARTY_NOTICES](THIRD_PARTY_NOTICES.md)</sub>
