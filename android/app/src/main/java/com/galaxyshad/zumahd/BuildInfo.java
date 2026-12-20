package com.galaxyshad.zumahd;

import android.content.Context;
import android.content.pm.PackageInfo;

final class BuildInfo {
    static long versionCode(Context c) {
        try {
            PackageInfo p = c.getPackageManager().getPackageInfo(c.getPackageName(), 0);
            return p.getLongVersionCode();
        } catch (Exception e) { return 0; }
    }
}
