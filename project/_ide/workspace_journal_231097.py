# 2025-06-11T18:33:29.645588
import vitis

client = vitis.create_client()
client.set_workspace(path="project")

comp = client.create_hls_component(name = "hls_project",cfg_file = ["hls_config.cfg"],template = "empty_hls_component")

