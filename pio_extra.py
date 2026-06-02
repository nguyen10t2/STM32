Import("env") # type: ignore

# Force hard-float flags into the linker command.
env.Append( # type: ignore
    LINKFLAGS=[
        "-mcpu=cortex-m4",
        "-mthumb",
        "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=hard",
    ]
)
