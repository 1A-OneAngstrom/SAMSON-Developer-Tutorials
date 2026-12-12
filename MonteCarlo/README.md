# State updater: Metropolis Monte Carlo

Propose particle displacements and accept or reject a trial. Start with [SEMonteCarloStateUpdater](source/SEMonteCarloStateUpdater.cpp).

Each trial moves distinct particles. If the trial is rejected, the updater restores their positions and recalculates the interactions.

[Step-by-step tutorial](https://documentation.samson-connect.net/developers/latest/tutorials/monte-carlo/)
