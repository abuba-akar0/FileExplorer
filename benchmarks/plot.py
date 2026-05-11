#!/usr/bin/env python3
"""
FileExplorer Benchmark Plotter
Visualizes parallel speedup and efficiency metrics
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os
import sys

# Amdahl's Law function
def amdahls_law(n_threads, f_serial):
    """Calculate speedup using Amdahl's Law: S(n) = 1 / (f + (1-f)/n)"""
    return 1.0 / (f_serial + (1.0 - f_serial) / n_threads)

def main():
    csv_path = os.path.join(os.path.dirname(__file__), 'results.csv')

    # Check if CSV exists
    if not os.path.exists(csv_path):
        print(f"Error: {csv_path} not found. Run benchmark first with --benchmark flag.")
        sys.exit(1)

    # Read CSV
    df = pd.read_csv(csv_path)
    print("\n=== Benchmark Results ===\n")
    print(df.to_string(index=False))

    # Extract data
    threads = df['threads'].values
    measured_speedup = df['speedup'].values
    efficiency = df['efficiency'].values

    # Create figure with 2 subplots
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

    # Set style
    plt.style.use('seaborn-v0_8')

    # ============================================
    # LEFT SUBPLOT: Speedup vs Threads
    # ============================================

    # Plot measured speedup as bars
    ax1.bar(threads, measured_speedup, color='steelblue', alpha=0.7,
            label='Measured speedup', width=0.6)

    # Generate thread range for smooth lines
    thread_range = np.linspace(1, max(threads), 100)

    # Amdahl's Law curves
    amdahl_05 = [amdahls_law(n, 0.05) for n in thread_range]
    amdahl_10 = [amdahls_law(n, 0.10) for n in thread_range]
    ideal_linear = thread_range  # y = x

    # Plot lines
    ax1.plot(thread_range, amdahl_05, '--', color='orange', linewidth=2,
             label='Amdahl f=5%')
    ax1.plot(thread_range, amdahl_10, '--', color='red', linewidth=2,
             label='Amdahl f=10%')
    ax1.plot(thread_range, ideal_linear, ':', color='green', linewidth=2,
             label='Ideal linear')

    ax1.set_xlabel('Thread count', fontsize=11)
    ax1.set_ylabel('Speedup', fontsize=11)
    ax1.set_title('Measured vs Amdahl Speedup', fontsize=12, fontweight='bold')
    ax1.grid(True, alpha=0.3)
    ax1.legend(loc='best', fontsize=9)
    ax1.set_xticks(threads)

    # ============================================
    # RIGHT SUBPLOT: Efficiency vs Threads
    # ============================================

    ax2.plot(threads, efficiency, 'o-', color='teal', linewidth=2,
             markersize=8, label='Efficiency')

    # Ideal line at 100%
    ax2.axhline(y=100, color='red', linestyle='--', linewidth=2, label='Ideal (100%)')

    ax2.set_xlabel('Thread count', fontsize=11)
    ax2.set_ylabel('Efficiency (%)', fontsize=11)
    ax2.set_title('Parallel Efficiency', fontsize=12, fontweight='bold')
    ax2.set_ylim(0, 110)
    ax2.grid(True, alpha=0.3)
    ax2.legend(loc='best', fontsize=9)
    ax2.set_xticks(threads)

    # Adjust layout and save
    plt.tight_layout()

    output_path = os.path.join(os.path.dirname(__file__), 'speedup_chart.png')
    plt.savefig(output_path, dpi=150, bbox_inches='tight')
    print(f"\n✓ Chart saved to: {output_path}")

    # Print summary
    print("\n=== Analysis Summary ===\n")

    best_speedup = measured_speedup.max()
    best_threads = threads[measured_speedup.argmax()]
    print(f"Best speedup: {best_speedup:.2f}x at {best_threads} threads")

    best_efficiency = efficiency.max()
    best_eff_threads = threads[efficiency.argmax()]
    print(f"Best efficiency: {best_efficiency:.1f}% at {best_eff_threads} threads")

    # Calculate average difference from Amdahl (f=0.08)
    f_serial = 0.08
    amdahl_values = [amdahls_law(n, f_serial) for n in threads]
    avg_diff = np.mean(np.abs(measured_speedup - amdahl_values))
    print(f"Average deviation from Amdahl (f=8%): {avg_diff:.3f}x")

    print("\n✓ Complete!\n")

if __name__ == '__main__':
    main()

