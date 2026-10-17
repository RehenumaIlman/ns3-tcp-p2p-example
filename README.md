# ns-3 TCP over Point-to-Point — Bulk Transfer Simulation

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![ns-3](https://img.shields.io/badge/ns--3-3.3x-0A7BBB)
![Wireshark](https://img.shields.io/badge/PCAP-Wireshark-1679A7?logo=wireshark&logoColor=white)

This is a minimal, well-scoped **[ns-3](https://www.nsnam.org/)** discrete-event network simulation. A TCP bulk sender saturates a **5 Mbps / 2 ms point-to-point link** between two nodes, and every packet is captured to PCAP for analysis in Wireshark or `tcpdump`.

Use it as a starting template for TCP congestion-control experiments, throughput and latency studies, or learning the ns-3 helper API.

---

## Topology

```text
   n0 (BulkSend client)                        n1 (PacketSink server)
   10.1.1.1  ─────────────── P2P link ───────────────  10.1.1.2 : 8080
                       DataRate = 5 Mbps
                       Delay    = 2 ms
```

| Parameter | Value |
|---|---|
| Nodes | 2 |
| Link | `PointToPointHelper`, 5 Mbps, 2 ms propagation delay |
| Addressing | `10.1.1.0/24` |
| Transport | TCP (`ns3::TcpSocketFactory`, default congestion control) |
| Traffic source | `BulkSendHelper` on n0, `MaxBytes = 0` (unlimited), active 1 s → 10 s |
| Traffic sink | `PacketSinkHelper` on n1, port 8080, active 0 s → 10 s |
| Routing | `Ipv4GlobalRoutingHelper::PopulateRoutingTables()` |
| Time resolution | nanoseconds |
| Tracing | `EnablePcapAll("tcp_p2p")` → `tcp_p2p-0-0.pcap`, `tcp_p2p-1-0.pcap` |

---

## Prerequisites

- ns-3 **3.30 or later** (tested with the CMake-based `ns3` build tool, 3.36+)
- A C++17 compiler (GCC ≥ 9 or Clang ≥ 10), CMake, and Python 3
- *(Optional)* Wireshark or `tcpdump` for inspecting traces

## Build & Run

1. Install ns-3, if you don't have it yet:

   ```bash
   git clone https://gitlab.com/nsnam/ns-3-dev.git
   cd ns-3-dev
   ./ns3 configure --enable-examples
   ./ns3 build
   ```

2. Copy the simulation into the `scratch/` folder:

   ```bash
   cp /path/to/ns3-tcp-p2p-example/tcp-p2p-example.cc scratch/
   ```

3. Run it:

   ```bash
   ./ns3 run scratch/tcp-p2p-example
   ```

   On older Waf-based releases (≤ 3.35), use `./waf --run scratch/tcp-p2p-example` instead.

4. Inspect the traces:

   ```bash
   tcpdump -nn -tt -r tcp_p2p-0-0.pcap | head
   wireshark tcp_p2p-1-0.pcap
   ```

---

## Analysing the Results

| Metric | How to get it |
|---|---|
| **Throughput** | Wireshark → *Statistics → Conversations → TCP*, or *Statistics → I/O Graph*. It should approach the 5 Mbps link capacity once slow start ends. |
| **RTT** | Wireshark → *Statistics → TCP Stream Graphs → Round Trip Time*. The baseline is about 4 ms plus serialisation and queuing delay. |
| **Congestion window** | Wireshark → *TCP Stream Graphs → Window Scaling*, or attach a `CongestionWindow` trace source in code |
| **Bytes received** | Add `DynamicCast<PacketSink>(sinkApp.Get(0))->GetTotalRx()` after `Simulator::Run()` |

Expected bandwidth-delay product: `5 Mbps × 4 ms RTT ≈ 2.5 KB`.

---

## Extending the Experiment

```cpp
// Switch the TCP congestion-control algorithm (e.g., Cubic, BBR, NewReno)
Config::SetDefault("ns3::TcpL4Protocol::SocketType",
                   TypeIdValue(TypeId::LookupByName("ns3::TcpCubic")));

// Make the link a bottleneck with a finite queue
pointToPoint.SetQueue("ns3::DropTailQueue", "MaxSize", StringValue("50p"));

// Collect per-flow statistics
FlowMonitorHelper flowmon;
Ptr<FlowMonitor> monitor = flowmon.InstallAll();
// ... after Simulator::Run():
monitor->SerializeToXmlFile("tcp_p2p.flowmon", true, true);
```

Ideas for further work:

- Compare NewReno, Cubic, and BBR throughput and fairness under the same link
- Sweep `DataRate` and `Delay` to study how the bandwidth-delay product affects utilisation
- Add an error model (`RateErrorModel`) to measure TCP behaviour under packet loss
- Expose parameters through `CommandLine` so you can sweep them from scripts

---

## Repository Structure

```text
ns3-tcp-p2p-example/
├── tcp-p2p-example.cc   # The full simulation script
└── README.md
```

## References

- [ns-3 tutorial](https://www.nsnam.org/docs/tutorial/html/)
- [ns-3 TCP model documentation](https://www.nsnam.org/docs/models/html/tcp.html)
- [Point-to-Point model](https://www.nsnam.org/docs/models/html/point-to-point.html)
