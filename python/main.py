import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation
from matplotlib.animation import FuncAnimation

import barneshut

G = 1.0
n_cluster = 4000
epsilon = 0.05

def generate_cluster(n, a, m=1.0, seed=5):
    rng = np.random.default_rng(seed)
    m_tot = m*n
    u = rng.uniform(0, 1, size=n)
    r = a / np.sqrt(u**(-2/3) - 1)
    theta = rng.uniform(0, 2*np.pi, size=n)
    positions = np.stack([r*np.cos(theta), r*np.sin(theta)], axis=1)

    sigma = np.sqrt(G*m_tot / (6*np.sqrt(r**2 + a**2)))
    velocities = rng.normal(0, 1, size=(n, 2)) * sigma[:, None]

    return positions, velocities

def generate_interacting_clusters(n_cluster, separation, v_approach, impact_param=0.0, m=1.0):
    pos1, v1 = generate_cluster(n_cluster, 5.0, seed=5)
    pos2, v2 = generate_cluster(n_cluster, 5.0, seed=6)

    pos1 += np.array([-separation/2,  impact_param/2])
    pos2 += np.array([ separation/2, -impact_param/2])

    v1 += np.array([ v_approach/2, 0.0])
    v2 += np.array([-v_approach/2, 0.0])

    positions  = np.concat((pos1, pos2), axis=0)
    velocities = np.concat((v1, v2), axis=0)

    for i in range(n_cluster*2):
        barneshut.add_body(
            m,
            positions[i, 0],
            positions[i, 1],
            velocities[i, 0],
            velocities[i, 1]
        )

    barneshut.initialize_forces()

def main():
    generate_interacting_clusters(n_cluster, 100, 11.0, 25.0)

    dt = 0.005
    step_count = 4500
    n_total = n_cluster*2
    pos_hist = np.empty((step_count, n_total, 2))
    vel_hist = np.empty((step_count, n_total, 2))

    print("Running simulation...")

    for i in range(step_count):
        barneshut.step(dt)
        pos_hist[i] = barneshut.get_positions()
        vel_hist[i] = barneshut.get_velocities()

    print("Simulation complete, animating...")

    fig, axis = plt.subplots()
    axis.set_title("Collision of two 2D clusters")
    axis.set_xlabel("x (unitless)")
    axis.set_ylabel("y (unitless)")
    axis.set_xticks([])
    axis.set_yticks([])
    axis.set_xlim(-100, 100)
    axis.set_ylim(-100, 100)
    axis.set_aspect('equal', 'box')

    scat = axis.scatter([], [], s=2, alpha=0.5)
    colors = np.array(['tab:red']*n_cluster + ['tab:green']*n_cluster)
    scat.set_color(colors)
    scat.set_clim(0, 17)

    sim_info = axis.text(
        0.05,
        0.95,
        '',
        transform=axis.transAxes,
        color='black',
        fontsize=10,
        verticalalignment='top',
        horizontalalignment='left',
        bbox=dict(facecolor='white', alpha=1.0, edgecolor='black', pad=3)
    )

    def update(frame):
        scat.set_offsets(pos_hist[frame])
        sim_info.set_text(f"N = {n_total}\ndt = {dt}\ntime = {dt * frame:0.1f}")

        return scat, sim_info

    ani = FuncAnimation(fig, update, frames=len(pos_hist), interval=16, blit=True, cache_frame_data=False)
    writer = animation.FFMpegWriter(fps=60, codec='libx264', bitrate=500)
    ani.save("animation.mp4", writer=writer)

    print("Animation saved.")

if __name__ == "__main__":
    main()