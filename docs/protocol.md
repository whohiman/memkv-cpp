# RESP2 Protocol

`memkv::resp` implements encoding for simple strings (`+`), errors (`-`), integers (`:`), bulk strings (`$`), null bulk (`$-1`), and arrays (`*`), plus `decode_command_array`.
