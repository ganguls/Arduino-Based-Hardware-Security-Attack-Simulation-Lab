import serial
import time
from rich.console import Console
from rich.table import Table
from rich.live import Live
from rich.panel import Panel

# Configuration - Update these to match your Arduino COM ports
RELAY_PORT = 'COM3'  # Example port
BAUD_RATE = 9600

console = Console()

def run_dashboard():
    try:
        ser = serial.Serial(RELAY_PORT, BAUD_RATE, timeout=1)
        console.print(f"[bold green]Connected to Relay on {RELAY_PORT}[/bold green]")
    except Exception as e:
        console.print(f"[bold red]Error: Could not connect to {RELAY_PORT}[/bold red]")
        console.print("[yellow]Please check the COM port in dashboard.py and ensure Arduino is connected.[/yellow]")
        return

    table = Table(title="Hardware Security Lab - MITM Live Monitor")
    table.add_column("Timestamp", style="cyan")
    table.add_column("Source", style="magenta")
    table.add_column("Intercepted Data", style="green")
    table.add_column("Action Taken", style="bold yellow")

    with Live(table, refresh_per_second=4):
        while True:
            if ser.in_waiting > 0:
                line = ser.readline().decode('utf-8').strip()
                
                if "[INTERCEPTED]" in line:
                    data = line.split(": ")[1]
                    timestamp = time.strftime("%H:%M:%S")
                    
                    # Logic to determine next lines from serial for the action
                    next_line = ser.readline().decode('utf-8').strip()
                    action = "Unknown"
                    if "[LOG]" in next_line:
                        action = next_line.split(": ")[1]
                    
                    table.add_row(timestamp, "Device A", data, action)
                    
                    # Keep table size manageable
                    if len(table.rows) > 15:
                        table.rows.pop(0)

if __name__ == "__main__":
    console.print(Panel.fit(
        "Arduino Hardware Security Attack Simulation Lab\n[bold white]Man-in-the-Middle Educational Dashboard[/bold white]",
        style="bold blue"
    ))
    run_dashboard()
