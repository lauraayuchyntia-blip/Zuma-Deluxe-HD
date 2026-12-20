package com.galaxyshad.zumahd;

import android.content.res.AssetManager;
import android.os.Bundle;
import org.libsdl.app.SDLActivity;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

/** SDLActivity that first unpacks the APK assets (game `content`) to internal storage,
 *  because the C code reads them with plain fopen(). settings/progress files live there too. */
public class ZumaActivity extends SDLActivity {
    private static final String[] ROOTS = {"fonts", "images", "levels", "music", "sounds"};

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "main" };
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        try {
            extractAssetsIfNeeded();
        } catch (IOException e) {
            throw new RuntimeException("Failed to unpack game assets", e);
        }
        super.onCreate(savedInstanceState);
    }

    private void extractAssetsIfNeeded() throws IOException {
        File dst = getFilesDir();
        File marker = new File(dst, ".assets_v" + BuildInfo.versionCode(this));
        if (marker.exists()) return;
        AssetManager am = getAssets();
        for (String root : ROOTS) copyTree(am, root, new File(dst, root));
        marker.createNewFile();
    }

    private void copyTree(AssetManager am, String src, File dst) throws IOException {
        String[] kids = am.list(src);
        if (kids != null && kids.length > 0) {
            dst.mkdirs();
            for (String k : kids) copyTree(am, src + "/" + k, new File(dst, k));
            return;
        }
        dst.getParentFile().mkdirs();
        try (InputStream in = am.open(src); OutputStream out = new FileOutputStream(dst)) {
            byte[] buf = new byte[1 << 16];
            int n;
            while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
        }
    }
}
