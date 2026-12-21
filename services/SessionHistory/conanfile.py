# Created once by codegen; safe to edit.
from conan import ConanFile


class AccelByteSdkConan(ConanFile):
    python_requires = "accelbyte-sdk-base/0.1.0"
    python_requires_extend = "accelbyte-sdk-base.AccelByteRecipe"
    kind = "service"
    module = "SessionHistory"
