# 2025-06-12T09:45:19.612066
import vitis

client = vitis.create_client()
client.set_workspace(path="project")

client.delete_component(name="hls_project")

client.delete_component(name="hls_project")

comp = client.get_component(name="hls_project")
comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

comp.run(operation="SYNTHESIS")

