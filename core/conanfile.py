from conan import ConanFile


class AccelByteSdkCoreConan(ConanFile):
    python_requires = "accelbyte-sdk-base/0.1.0"
    python_requires_extend = "accelbyte-sdk-base.AccelByteRecipe"
    kind = "core"
