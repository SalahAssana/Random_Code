import numpy as np
from scipy.integrate import odeint
import matplotlib.pyplot as plt

class SEIRModel:
    def __init__(self, N, beta, gamma, delta):
        self.N = N
        self.beta = beta
        self.gamma = gamma
        self.delta = delta

    def equations(self, state, t):
        S, E, I, R = state
        dS_dt = -self.beta * S * (E + I) / self.N
        dE_dt = self.beta * S * (E + I) / self.N - self.gamma * E
        dI_dt = self.gamma * E - self.delta * I
        dR_dt = self.delta * I
        return [dS_dt, dE_dt, dI_dt, dR_dt]

    def simulate(self, t_span):
        state0 = [self.N - 1, 1, 0, 0]
        sol = odeint(self.equations, state0, np.linspace(0, t_span))
        return sol

class BayesFilter:
    def __init__(self, prior, likelihood, observations):
        self.prior = prior
        self.likelihood = likelihood
        self.observations = observations

    def update(self, new_observation):
        for i, obs in enumerate(self.observations):
            if obs == new_observation:
                self.prior[i] *= self.likelihood[i]
                break
        return self.prior / np.sum(self.prior)

if __name__ == '__main__':
    N = 1000
    beta = 0.0005
    gamma = 0.1
    delta = 0.02

    model = SEIRModel(N, beta, gamma, delta)
    t_span = 30

    sol = model.simulate(t_span)

    prior = np.array([0.7, 0.3])
    likelihood = np.array([[0.8, 0.2], [0.9, 0.1]])
    observations = [0, 1, 1, 1, 0, 1, 1, 1, 1, 0]

    filter = BayesFilter(prior, likelihood, observations)

    for i in range(len(observations)):
        prior = filter.update(observations[i])
        print(f"After observation {i+1}: Prior={prior}")

    plt.plot(np.linspace(0, t_span), sol[:, 2], label='Infected')
    plt.xlabel('Time (days)')
    plt.ylabel('Number of Infected')
    plt.title('Epidemiological Modeling')
    plt.show()