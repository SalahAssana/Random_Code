% Particle Simulation - Advanced Complexity Project

classdef Particle < handle
    % Define a particle class to represent individual particles in the simulation
    
    properties
        position;  % Current position of the particle
        velocity;  % Current velocity of the particle
        mass;      % Mass of the particle
        radius;    % Radius of the particle (for collision detection)
    end
    
    methods
        function this = Particle(x, y, vx, vy, m, r)
            % Constructor for the particle class
            
            this.position = [x, y];
            this.velocity = [vx, vy];
            this.mass = m;
            this.radius = r;
        end
        
        function update(this, dt)
            % Update the particle's position and velocity based on its velocity
            this.position = this.position + this.velocity * dt;
        end
        
        function collide(this, other)
            % Handle a collision between two particles
            
            if distance(this, other) < (this.radius + other.radius)
                % Calculate the new velocities after the collision
                
                v1n = (2*other.mass*(this.velocity(1)-other.velocity(1))+2*this.mass*(other.velocity(1)-(this.velocity(1)-2*(other.position(1)-this.position(1))/distance(this, other)*(this.velocity(1)-other.velocity(1)))))/(2*(this.mass+other.mass));
                v2n = (2*this.mass*(other.velocity(1)-this.velocity(1))+2*other.mass*(this.velocity(1)-(other.velocity(1)-2*(this.position(1)-other.position(1))/distance(this, other)*(this.velocity(1)-other.velocity(1)))))/(2*(this.mass+other.mass));
                
                this.velocity = [v1n, 0];
                other.velocity = [v2n, 0];
            end
        end
        
        function d = distance(this, other)
            % Calculate the Euclidean distance between two particles
            
            d = sqrt(sum((this.position - other.position).^2));
        end
    end
end

classdef World < handle
    % Define a world class to manage the simulation
    
    properties
        particles;  % List of particles in the simulation
        dt;         % Time step for updating the simulation
    end
    
    methods
        function this = World(dt)
            % Constructor for the world class
            
            this.particles = [];
            this.dt = dt;
        end
        
        function update(this)
            % Update the positions and velocities of all particles in the simulation
            
            for i = 1:length(this.particles)
                this.particles(i).update(this.dt);
                
                for j = i+1:length(this.particles)
                    this.particles(i).collide(this.particles(j));
                end
            end
        end
        
        function simulate(this, num_steps)
            % Run the simulation for a specified number of steps
            
            for i = 1:num_steps
                this.update();
                
                % Print the current state of the simulation (optional)
                fprintf('Step %d:\n', i);
                for j = 1:length(this.particles)
                    fprintf('Particle %d: Position (%f, %f), Velocity (%f, %f)\n', j, this.particles(j).position(1), this.particles(j).position(2), this.particles(j).velocity(1), this.particles(j).velocity(2));
                end
                fprintf('\n');
            end
        end
    end
end

% Create a world with 5 particles and run the simulation for 10 steps
world = World(0.01);
particles = {};
for i = 1:5
    particles{end+1} = Particle(rand(), rand(), rand(), rand(), 1, 0.1);
end
world.particles = particles;
world.simulate(10);