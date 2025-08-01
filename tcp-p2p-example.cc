#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"

using namespace ns3;

NS_LOG_COMPONENT_DEFINE ("TcpP2PExample");

int main (int argc, char *argv[]) {
    Time::SetResolution (Time::NS);
    LogComponentEnable ("TcpP2PExample", LOG_LEVEL_INFO);

    NodeContainer nodes;
    nodes.Create (2);

    PointToPointHelper pointToPoint;
    pointToPoint.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
    pointToPoint.SetChannelAttribute ("Delay", StringValue ("2ms"));

    NetDeviceContainer devices;
    devices = pointToPoint.Install (nodes);

    InternetStackHelper stack;
    stack.Install (nodes);

    Ipv4AddressHelper address;
    address.SetBase ("10.1.1.0", "255.255.255.0");

    Ipv4InterfaceContainer interfaces = address.Assign (devices);

    uint16_t sinkPort = 8080;
    Address sinkAddress (InetSocketAddress (interfaces.GetAddress (1), 
sinkPort));
    PacketSinkHelper packetSinkHelper ("ns3::TcpSocketFactory", 
sinkAddress);
    ApplicationContainer sinkApp = packetSinkHelper.Install (nodes.Get 
(1));
    sinkApp.Start (Seconds (0.));
    sinkApp.Stop (Seconds (10.));

    BulkSendHelper source ("ns3::TcpSocketFactory", sinkAddress);
    source.SetAttribute ("MaxBytes", UintegerValue (0));
    ApplicationContainer sourceApp = source.Install (nodes.Get (0));
    sourceApp.Start (Seconds (1.));
    sourceApp.Stop (Seconds (10.));

    Ipv4GlobalRoutingHelper::PopulateRoutingTables ();
    pointToPoint.EnablePcapAll ("tcp_p2p");

    Simulator::Run ();
    Simulator::Destroy ();
    return 0;
}

