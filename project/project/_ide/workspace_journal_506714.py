# 2025-06-12T12:22:30.740368
import vitis

client = vitis.create_client()
client.set_workspace(path="project")

comp = client.get_component(name="hls_project")
comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

