# Poker Mind

A poker bot written in C++23 that learns how its opponents play, estimates its chances with multithreaded Monte Carlo simulation, and picks actions by expected value, bluffing occasionally along the way.

## Overview

I wanted to build a simplified version of poker and then build a bot that can play it. Most of the simplifications are quality-of-life changes (for example, only a small blind is posted, and betting is simplified) and don't change the underlying maths of the game. The simulator still handles streets, betting rounds, all-ins, side pots, showdowns and split pots.

The bot makes decisions by combining probability theory with a learned model of each opponent, rather than by following fixed rules.

## Features

- **Full hand simulator**: Deck, hand evaluation, pre-flop through river, betting rounds, side pots and showdown.
- **Monte Carlo win probability**: Equity is estimated by simulating the remaining cards many times, spread across all available CPU threads.
- **Expected-value decisions**: A set of candidate legal actions (fold, call/check, a range of raise sizes, all-in) is scored by expected value, and the bot chooses among the near-best options.
- **Opponent modelling**: The bot learns each opponent's behaviour over many hands (see below).
- **Biased opponent ranges**: Opponent hands are sampled from a weighted distribution instead of uniformly at random, so a player who raises is assumed to be more likely to hold a strong hand.
- **Occasional bluffing**: Bluffs emerge from the action-selection step. They happen often enough to stay unpredictable, but not so often that the bot is punished heavily.
- **Human player support**: A `HumanPolicy` lets you play against the bot from the terminal.
- **Test suite**: Custom tests for the core classes, evaluator, probability code, expected-value maths, the AI policy and the simulator.

## How It Works

### Monte Carlo and multithreading
Win probability is computed by repeatedly dealing out the unknown cards and counting how often the bot's hand wins. The simulations are split into chunks and run in parallel with `std::async`, one chunk per hardware thread, then combined.

### Probability theory and expected values
For a call, the bot compares its equity against the pot odds (`equity * pot - (1 - equity) * toCall`). For a raise, it uses an expected-value model that accounts for the chance that opponents fold, the chance they call with a stronger range, and the size of the bet relative to the pot.

### Biased distributions
Instead of assuming opponents hold random cards, possible two-card hands are ranked by strength against the board and sampled from a cumulative distribution weighted by a per-opponent value. That weight starts neutral and moves up or down based on how the opponent has acted during the hand.

### Opponent model (alpha/beta ratio)
Each opponent has a model built from Beta-style counters (an alpha and a beta for each trait), with the rate estimated as `alpha / (alpha + beta)`. Three traits are tracked:

- **Fold rate**: how often they fold when facing a bet.
- **Bluff rate**: how often they raise with a weak hand.
- **Fear**: how they respond to strong hands when facing a bet.

At showdown, the revealed hands are compared with how the opponent acted earlier in the hand, and the counters are updated. The model therefore sharpens as more hands are played, and the bot adjusts how much it believes a raise, call or fold.

### Action selection and bluffing
The bot scores every candidate action by expected value, keeps those within a tolerance of the best, and picks among them with a softmax-style probability. This makes the bot slightly unpredictable and lets it occasionally choose an aggressive line with a weak hand. Because only near-optimal actions are eligible, bluffs stay occasional and don't cost much.

## Implementation Details
 
- C++23 with modular separation between game logic (`core`, `main`), policies (`ai`), and probability calculations (`MonteCarlo`).
- Parallel Monte Carlo simulation using `std::async`.
- Randomized action selection using `std::discrete_distribution`.
- Custom hand evaluation and opponent range sampling.
- Weighted range estimation: each opponent's hand strength is tracked in log-odds space and converted back with a sigmoid, so every action nudges the estimate smoothly.
- Softmax action selection: only actions within 15% of the best expected value are eligible, and the choice among them is weighted by a temperature that scales with the stakes.
- Automated tests covering game mechanics, probability calculations, and AI decisions.


## Project Structure

```
sourceFiles/
├── ai/          Policies: AI, human, and the decision interface
├── core/        Cards, deck, hands and hand evaluation
├── MonteCarlo/  Simulation, hand ranges and expected-value calculations
├── main/        Game simulator and entry point
└── tests/       Test suite
```

## Build and Run

Requires a compiler with C++23 support.

```bash
make
make run 
```

To run the tests, uncomment `runTests();` in `sourceFiles/main/Main.cpp` and rebuild.

## Results

I couldn't train or test the bot against real players, so I evaluated it by self-play: multiple copies of the bot played against each other over 1000 games. Every player's profit converged towards 0.

This is the result I'd expect from identical agents in a zero-sum game, and it is consistent with the symmetry of the self-play setup. 
It isn't a proof of a Nash equilibrium and it says nothing yet about performance against human players or differently built bots.

## References

- Inspired by research in multiplayer poker AI, particularly Brown and Sandholm's work on Pluribus.