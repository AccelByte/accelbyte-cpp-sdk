from conan import ConanFile


class AccelByteSdkWsWrapperConan(ConanFile):
    python_requires = "accelbyte-sdk-base/0.1.0"
    python_requires_extend = "accelbyte-sdk-base.AccelByteRecipe"
    kind = "wrapper"
    module = "ws"
    wraps = ("Lobby", "Chat", "Dshub", "Watchdog")
