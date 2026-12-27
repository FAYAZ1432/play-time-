
  var Module = typeof Module !== 'undefined' ? Module : {};

  if (!Module['expectedDataFileDownloads']) Module['expectedDataFileDownloads'] = 0;
  Module['expectedDataFileDownloads']++;
  (() => {
    // Do not attempt to redownload the virtual filesystem data when in a pthread or a Wasm Worker context.
    var isPthread = typeof ENVIRONMENT_IS_PTHREAD !== 'undefined' && ENVIRONMENT_IS_PTHREAD;
    var isWasmWorker = typeof ENVIRONMENT_IS_WASM_WORKER !== 'undefined' && ENVIRONMENT_IS_WASM_WORKER;
    if (isPthread || isWasmWorker) return;
    async function loadPackage(metadata) {

      var PACKAGE_PATH = '';
      if (typeof window === 'object') {
        PACKAGE_PATH = window['encodeURIComponent'](window.location.pathname.substring(0, window.location.pathname.lastIndexOf('/')) + '/');
      } else if (typeof process === 'undefined' && typeof location !== 'undefined') {
        // web worker
        PACKAGE_PATH = encodeURIComponent(location.pathname.substring(0, location.pathname.lastIndexOf('/')) + '/');
      }
      var PACKAGE_NAME = 'base.data';
      var REMOTE_PACKAGE_BASE = 'base.data';
      var REMOTE_PACKAGE_NAME = Module['locateFile'] ? Module['locateFile'](REMOTE_PACKAGE_BASE, '') : REMOTE_PACKAGE_BASE;
      var REMOTE_PACKAGE_SIZE = metadata['remote_package_size'];

      async function fetchRemotePackage(packageName, packageSize) {
        
        if (!Module['dataFileDownloads']) Module['dataFileDownloads'] = {};
        try {
          var response = await fetch(packageName);
        } catch (e) {
          throw new Error(`Network Error: ${packageName}`, {e});
        }
        if (!response.ok) {
          throw new Error(`${response.status}: ${response.url}`);
        }

        const chunks = [];
        const headers = response.headers;
        const total = Number(headers.get('Content-Length') || packageSize);
        let loaded = 0;

        Module['setStatus'] && Module['setStatus']('Downloading data...');
        const reader = response.body.getReader();

        while (1) {
          var {done, value} = await reader.read();
          if (done) break;
          chunks.push(value);
          loaded += value.length;
          Module['dataFileDownloads'][packageName] = {loaded, total};

          let totalLoaded = 0;
          let totalSize = 0;

          for (const download of Object.values(Module['dataFileDownloads'])) {
            totalLoaded += download.loaded;
            totalSize += download.total;
          }

          Module['setStatus'] && Module['setStatus'](`Downloading data... (${totalLoaded}/${totalSize})`);
        }

        const packageData = new Uint8Array(chunks.map((c) => c.length).reduce((a, b) => a + b, 0));
        let offset = 0;
        for (const chunk of chunks) {
          packageData.set(chunk, offset);
          offset += chunk.length;
        }
        return packageData.buffer;
      }

      var fetchPromise;
      var fetched = Module['getPreloadedPackage'] && Module['getPreloadedPackage'](REMOTE_PACKAGE_NAME, REMOTE_PACKAGE_SIZE);

      if (!fetched) {
        // Note that we don't use await here because we want to execute the
        // the rest of this function immediately.
        fetchPromise = fetchRemotePackage(REMOTE_PACKAGE_NAME, REMOTE_PACKAGE_SIZE);
      }

    async function runWithFS(Module) {

      function assert(check, msg) {
        if (!check) throw new Error(msg);
      }
Module['FS_createPath']("/", "assets", true, true);
Module['FS_createPath']("/assets", "audio", true, true);
Module['FS_createPath']("/assets/audio", "footsteps", true, true);
Module['FS_createPath']("/assets/audio", "monster", true, true);
Module['FS_createPath']("/assets/audio", "sfx", true, true);
Module['FS_createPath']("/assets", "boards", true, true);
Module['FS_createPath']("/assets", "data", true, true);
Module['FS_createPath']("/assets", "fonts", true, true);
Module['FS_createPath']("/assets", "shaders", true, true);
Module['FS_createPath']("/assets", "textures", true, true);
Module['FS_createPath']("/assets/textures", "blue_metal_plate", true, true);
Module['FS_createPath']("/assets/textures", "concrete_floor_worn_001", true, true);
Module['FS_createPath']("/assets/textures", "concrete_panels", true, true);
Module['FS_createPath']("/assets/textures", "concrete_wall_006", true, true);
Module['FS_createPath']("/assets/textures", "concrete_wall_008", true, true);
Module['FS_createPath']("/assets/textures", "corrugated_iron", true, true);
Module['FS_createPath']("/assets/textures", "damaged_concrete_floor", true, true);
Module['FS_createPath']("/assets/textures", "dark_wooden_planks", true, true);
Module['FS_createPath']("/assets/textures", "factory_wall", true, true);
Module['FS_createPath']("/assets/textures", "floor_tiles_06", true, true);
Module['FS_createPath']("/assets/textures", "green_metal_rust", true, true);
Module['FS_createPath']("/assets/textures", "herringbone_parquet", true, true);
Module['FS_createPath']("/assets/textures", "interior_tiles", true, true);
Module['FS_createPath']("/assets/textures", "long_white_tiles", true, true);
Module['FS_createPath']("/assets/textures", "metal_grate_rusty", true, true);
Module['FS_createPath']("/assets/textures", "metal_plate", true, true);
Module['FS_createPath']("/assets/textures", "metal_plate_02", true, true);
Module['FS_createPath']("/assets/textures", "old_linoleum_flooring_01", true, true);
Module['FS_createPath']("/assets/textures", "painted_concrete_02", true, true);
Module['FS_createPath']("/assets/textures", "rusty_metal_02", true, true);
Module['FS_createPath']("/assets/textures", "rusty_metal_sheet", true, true);
Module['FS_createPath']("/assets/textures", "rusty_painted_metal", true, true);
Module['FS_createPath']("/assets/textures", "wood_table_001", true, true);
Module['FS_createPath']("/assets/textures", "wooden_panels", true, true);
Module['FS_createPath']("/assets/textures", "worn_plaster_wall", true, true);
Module['FS_createPath']("/assets/textures", "worn_tile_floor", true, true);
Module['FS_createPath']("/assets/textures", "yellow_plaster", true, true);

      async function processPackageData(arrayBuffer) {
        assert(arrayBuffer, 'Loading data file failed.');
        assert(arrayBuffer.constructor.name === ArrayBuffer.name, 'bad input to processPackageData ' + arrayBuffer.constructor.name);
        var byteArray = new Uint8Array(arrayBuffer);
        var curr;
        // Reuse the bytearray from the XHR as the source for file reads.
          for (var file of metadata['files']) {
            var name = file['filename'];
            var data = byteArray.subarray(file['start'], file['end']);
            // canOwn this data in the filesystem, it is a slice into the heap that will never change
        Module['FS_createDataFile'](name, null, data, true, true, true);
          }
          Module['removeRunDependency']('datafile_base.data');
      }
      Module['addRunDependency']('datafile_base.data');

      if (!Module['preloadResults']) Module['preloadResults'] = {};

      Module['preloadResults'][PACKAGE_NAME] = {fromCache: false};
      if (!fetched) {
        fetched = await fetchPromise;
      }
      await processPackageData(fetched);

    }
    // Detect whether the module JS file has already been loaded.
    if (Module['FS_createPath']) {
      runWithFS(Module);
    } else {
      if (!Module['preRun']) Module['preRun'] = [];
      Module['preRun'].push(runWithFS); // FS is not initialized yet, wait for it
    }

    }
    loadPackage({"files": [{"filename": "/assets/audio/footsteps/concrete_1.ogg", "start": 0, "end": 8889}, {"filename": "/assets/audio/footsteps/concrete_2.ogg", "start": 8889, "end": 17405}, {"filename": "/assets/audio/footsteps/concrete_3.ogg", "start": 17405, "end": 25612}, {"filename": "/assets/audio/footsteps/concrete_4.ogg", "start": 25612, "end": 34467}, {"filename": "/assets/audio/footsteps/concrete_5.ogg", "start": 34467, "end": 42813}, {"filename": "/assets/audio/footsteps/concrete_6.ogg", "start": 42813, "end": 51217}, {"filename": "/assets/audio/footsteps/metal_1.wav", "start": 51217, "end": 88769}, {"filename": "/assets/audio/footsteps/metal_2.wav", "start": 88769, "end": 118059}, {"filename": "/assets/audio/footsteps/metal_3.wav", "start": 118059, "end": 142009}, {"filename": "/assets/audio/footsteps/metal_4.wav", "start": 142009, "end": 181949}, {"filename": "/assets/audio/footsteps/metal_5.wav", "start": 181949, "end": 221007}, {"filename": "/assets/audio/footsteps/metal_6.wav", "start": 221007, "end": 262417}, {"filename": "/assets/audio/footsteps/soil_1.ogg", "start": 262417, "end": 272857}, {"filename": "/assets/audio/footsteps/soil_2.ogg", "start": 272857, "end": 281779}, {"filename": "/assets/audio/footsteps/soil_3.ogg", "start": 281779, "end": 290025}, {"filename": "/assets/audio/footsteps/soil_4.ogg", "start": 290025, "end": 299821}, {"filename": "/assets/audio/footsteps/soil_5.ogg", "start": 299821, "end": 308537}, {"filename": "/assets/audio/footsteps/soil_6.ogg", "start": 308537, "end": 317172}, {"filename": "/assets/audio/footsteps/tile_1.ogg", "start": 317172, "end": 326647}, {"filename": "/assets/audio/footsteps/tile_2.ogg", "start": 326647, "end": 336547}, {"filename": "/assets/audio/footsteps/tile_3.ogg", "start": 336547, "end": 346075}, {"filename": "/assets/audio/footsteps/tile_4.ogg", "start": 346075, "end": 356634}, {"filename": "/assets/audio/footsteps/tile_5.ogg", "start": 356634, "end": 367937}, {"filename": "/assets/audio/footsteps/tile_6.ogg", "start": 367937, "end": 378225}, {"filename": "/assets/audio/footsteps/water_1.ogg", "start": 378225, "end": 386304}, {"filename": "/assets/audio/footsteps/water_2.ogg", "start": 386304, "end": 395634}, {"filename": "/assets/audio/footsteps/water_3.ogg", "start": 395634, "end": 404663}, {"filename": "/assets/audio/footsteps/water_4.ogg", "start": 404663, "end": 469485}, {"filename": "/assets/audio/footsteps/wood_1.ogg", "start": 469485, "end": 476876}, {"filename": "/assets/audio/footsteps/wood_2.ogg", "start": 476876, "end": 484677}, {"filename": "/assets/audio/footsteps/wood_3.ogg", "start": 484677, "end": 490949}, {"filename": "/assets/audio/footsteps/wood_4.ogg", "start": 490949, "end": 498540}, {"filename": "/assets/audio/monster/breath.ogg", "start": 498540, "end": 526813}, {"filename": "/assets/audio/monster/burble_1.ogg", "start": 526813, "end": 575468}, {"filename": "/assets/audio/monster/burble_2.ogg", "start": 575468, "end": 618568}, {"filename": "/assets/audio/monster/claw_1.wav", "start": 618568, "end": 648402}, {"filename": "/assets/audio/monster/claw_2.wav", "start": 648402, "end": 672260}, {"filename": "/assets/audio/monster/claw_3.wav", "start": 672260, "end": 699522}, {"filename": "/assets/audio/monster/claw_4.wav", "start": 699522, "end": 725654}, {"filename": "/assets/audio/monster/claw_5.wav", "start": 725654, "end": 750750}, {"filename": "/assets/audio/monster/claw_6.wav", "start": 750750, "end": 774608}, {"filename": "/assets/audio/monster/claw_7.wav", "start": 774608, "end": 798466}, {"filename": "/assets/audio/monster/claw_8.wav", "start": 798466, "end": 822324}, {"filename": "/assets/audio/monster/fur_1.wav", "start": 822324, "end": 875288}, {"filename": "/assets/audio/monster/fur_2.wav", "start": 875288, "end": 928252}, {"filename": "/assets/audio/monster/fur_3.wav", "start": 928252, "end": 981216}, {"filename": "/assets/audio/monster/fur_4.wav", "start": 981216, "end": 1034180}, {"filename": "/assets/audio/monster/growl_1.ogg", "start": 1034180, "end": 1084395}, {"filename": "/assets/audio/monster/growl_2.ogg", "start": 1084395, "end": 1113997}, {"filename": "/assets/audio/monster/growl_3.ogg", "start": 1113997, "end": 1131481}, {"filename": "/assets/audio/monster/growl_4.ogg", "start": 1131481, "end": 1156466}, {"filename": "/assets/audio/monster/growl_5.ogg", "start": 1156466, "end": 1180674}, {"filename": "/assets/audio/monster/growl_6.ogg", "start": 1180674, "end": 1212512}, {"filename": "/assets/audio/monster/growl_7.ogg", "start": 1212512, "end": 1234499}, {"filename": "/assets/audio/monster/hurt_1.ogg", "start": 1234499, "end": 1258673}, {"filename": "/assets/audio/monster/hurt_2.ogg", "start": 1258673, "end": 1280281}, {"filename": "/assets/audio/monster/hurt_3.ogg", "start": 1280281, "end": 1304485}, {"filename": "/assets/audio/monster/roar_1.ogg", "start": 1304485, "end": 1320348}, {"filename": "/assets/audio/monster/roar_2.ogg", "start": 1320348, "end": 1348870}, {"filename": "/assets/audio/monster/roar_3.ogg", "start": 1348870, "end": 1373847}, {"filename": "/assets/audio/monster/scrape_1.wav", "start": 1373847, "end": 1547373}, {"filename": "/assets/audio/monster/scrape_2.wav", "start": 1547373, "end": 1694091}, {"filename": "/assets/audio/monster/scrape_3.wav", "start": 1694091, "end": 1858529}, {"filename": "/assets/audio/monster/scrape_4.wav", "start": 1858529, "end": 2012967}, {"filename": "/assets/audio/monster/scream_1.ogg", "start": 2012967, "end": 2051373}, {"filename": "/assets/audio/monster/scream_2.ogg", "start": 2051373, "end": 2088422}, {"filename": "/assets/audio/sfx/air_1.ogg", "start": 2088422, "end": 2123813}, {"filename": "/assets/audio/sfx/air_2.ogg", "start": 2123813, "end": 2141940}, {"filename": "/assets/audio/sfx/alarm_loop.wav", "start": 2141940, "end": 2318384}, {"filename": "/assets/audio/sfx/ambient_1_loop.ogg", "start": 2318384, "end": 2518820}, {"filename": "/assets/audio/sfx/ambient_2_loop.ogg", "start": 2518820, "end": 2576508}, {"filename": "/assets/audio/sfx/ambient_3_loop.ogg", "start": 2576508, "end": 2630330}, {"filename": "/assets/audio/sfx/ambient_4_loop.ogg", "start": 2630330, "end": 2814009}, {"filename": "/assets/audio/sfx/book_close.ogg", "start": 2814009, "end": 2823301}, {"filename": "/assets/audio/sfx/book_open.ogg", "start": 2823301, "end": 2831574}, {"filename": "/assets/audio/sfx/buzz_loop.wav", "start": 2831574, "end": 3003608}, {"filename": "/assets/audio/sfx/charge.wav", "start": 3003608, "end": 3144772}, {"filename": "/assets/audio/sfx/chase_loop.wav", "start": 3144772, "end": 3716924}, {"filename": "/assets/audio/sfx/cloth_1.ogg", "start": 3716924, "end": 3733432}, {"filename": "/assets/audio/sfx/cloth_2.ogg", "start": 3733432, "end": 3745219}, {"filename": "/assets/audio/sfx/cloth_3.ogg", "start": 3745219, "end": 3757651}, {"filename": "/assets/audio/sfx/correct.wav", "start": 3757651, "end": 3866181}, {"filename": "/assets/audio/sfx/cough_1.wav", "start": 3866181, "end": 3941181}, {"filename": "/assets/audio/sfx/cough_2.wav", "start": 3941181, "end": 4014879}, {"filename": "/assets/audio/sfx/creak_1.ogg", "start": 4014879, "end": 4030640}, {"filename": "/assets/audio/sfx/creak_2.ogg", "start": 4030640, "end": 4049652}, {"filename": "/assets/audio/sfx/creak_3.ogg", "start": 4049652, "end": 4060060}, {"filename": "/assets/audio/sfx/done.wav", "start": 4060060, "end": 4230330}, {"filename": "/assets/audio/sfx/door_iron_1.ogg", "start": 4230330, "end": 4254586}, {"filename": "/assets/audio/sfx/door_iron_2.ogg", "start": 4254586, "end": 4301745}, {"filename": "/assets/audio/sfx/door_wood_1.ogg", "start": 4301745, "end": 4319010}, {"filename": "/assets/audio/sfx/drip_1.wav", "start": 4319010, "end": 4352570}, {"filename": "/assets/audio/sfx/drip_2.wav", "start": 4352570, "end": 4386130}, {"filename": "/assets/audio/sfx/drip_3.wav", "start": 4386130, "end": 4419690}, {"filename": "/assets/audio/sfx/drip_4.wav", "start": 4419690, "end": 4453250}, {"filename": "/assets/audio/sfx/drone_loop.wav", "start": 4453250, "end": 5688094}, {"filename": "/assets/audio/sfx/far_1.ogg", "start": 5688094, "end": 5706522}, {"filename": "/assets/audio/sfx/far_2.ogg", "start": 5706522, "end": 5731903}, {"filename": "/assets/audio/sfx/far_3.ogg", "start": 5731903, "end": 5746972}, {"filename": "/assets/audio/sfx/far_4.ogg", "start": 5746972, "end": 5762504}, {"filename": "/assets/audio/sfx/far_5.ogg", "start": 5762504, "end": 5775844}, {"filename": "/assets/audio/sfx/generator_loop.ogg", "start": 5775844, "end": 5841975}, {"filename": "/assets/audio/sfx/glove_on.ogg", "start": 5841975, "end": 5852467}, {"filename": "/assets/audio/sfx/hand_back.wav", "start": 5852467, "end": 5881617}, {"filename": "/assets/audio/sfx/hand_hit_1.wav", "start": 5881617, "end": 5895773}, {"filename": "/assets/audio/sfx/hand_hit_2.wav", "start": 5895773, "end": 5909929}, {"filename": "/assets/audio/sfx/hand_hit_3.wav", "start": 5909929, "end": 5924085}, {"filename": "/assets/audio/sfx/hand_loop.wav", "start": 5924085, "end": 6043199}, {"filename": "/assets/audio/sfx/hand_shoot.wav", "start": 6043199, "end": 6080287}, {"filename": "/assets/audio/sfx/heart.wav", "start": 6080287, "end": 6159711}, {"filename": "/assets/audio/sfx/hum_loop.wav", "start": 6159711, "end": 6358205}, {"filename": "/assets/audio/sfx/key.ogg", "start": 6358205, "end": 6371820}, {"filename": "/assets/audio/sfx/latch.ogg", "start": 6371820, "end": 6382028}, {"filename": "/assets/audio/sfx/lever_1.ogg", "start": 6382028, "end": 6389768}, {"filename": "/assets/audio/sfx/lever_2.ogg", "start": 6389768, "end": 6397528}, {"filename": "/assets/audio/sfx/locker_1.ogg", "start": 6397528, "end": 6426627}, {"filename": "/assets/audio/sfx/locker_2.ogg", "start": 6426627, "end": 6444005}, {"filename": "/assets/audio/sfx/motor_loop.ogg", "start": 6444005, "end": 6567690}, {"filename": "/assets/audio/sfx/page_1.ogg", "start": 6567690, "end": 6585938}, {"filename": "/assets/audio/sfx/page_2.ogg", "start": 6585938, "end": 6598331}, {"filename": "/assets/audio/sfx/pant_1.wav", "start": 6598331, "end": 6877927}, {"filename": "/assets/audio/sfx/pant_2.wav", "start": 6877927, "end": 7139229}, {"filename": "/assets/audio/sfx/phone_buzz.wav", "start": 7139229, "end": 7214869}, {"filename": "/assets/audio/sfx/phone_dead.wav", "start": 7214869, "end": 7264305}, {"filename": "/assets/audio/sfx/pickup.ogg", "start": 7264305, "end": 7277882}, {"filename": "/assets/audio/sfx/pickup_big.wav", "start": 7277882, "end": 7427866}, {"filename": "/assets/audio/sfx/radio_in.wav", "start": 7427866, "end": 7463190}, {"filename": "/assets/audio/sfx/radio_loop.wav", "start": 7463190, "end": 7652864}, {"filename": "/assets/audio/sfx/radio_out.wav", "start": 7652864, "end": 7682014}, {"filename": "/assets/audio/sfx/rain_loop.wav", "start": 7682014, "end": 9446058}, {"filename": "/assets/audio/sfx/slam.wav", "start": 9446058, "end": 9602174}, {"filename": "/assets/audio/sfx/splash_1.ogg", "start": 9602174, "end": 9666996}, {"filename": "/assets/audio/sfx/splash_2.ogg", "start": 9666996, "end": 9713567}, {"filename": "/assets/audio/sfx/steam_loop.wav", "start": 9713567, "end": 9867961}, {"filename": "/assets/audio/sfx/stinger.wav", "start": 9867961, "end": 10026765}, {"filename": "/assets/audio/sfx/sword_on.wav", "start": 10026765, "end": 10123829}, {"filename": "/assets/audio/sfx/sword_swing_1.wav", "start": 10123829, "end": 10150333}, {"filename": "/assets/audio/sfx/sword_swing_2.wav", "start": 10150333, "end": 10176837}, {"filename": "/assets/audio/sfx/sword_swing_3.wav", "start": 10176837, "end": 10203341}, {"filename": "/assets/audio/sfx/thud_1.ogg", "start": 10203341, "end": 10210970}, {"filename": "/assets/audio/sfx/thud_2.ogg", "start": 10210970, "end": 10218873}, {"filename": "/assets/audio/sfx/thunder_1.wav", "start": 10218873, "end": 11259677}, {"filename": "/assets/audio/sfx/thunder_2.wav", "start": 11259677, "end": 12194641}, {"filename": "/assets/audio/sfx/tick.wav", "start": 12194641, "end": 12216737}, {"filename": "/assets/audio/sfx/torch.wav", "start": 12216737, "end": 12242495}, {"filename": "/assets/audio/sfx/unlock.ogg", "start": 12242495, "end": 12254929}, {"filename": "/assets/audio/sfx/vent_fall.ogg", "start": 12254929, "end": 12318943}, {"filename": "/assets/audio/sfx/water_loop.ogg", "start": 12318943, "end": 12391587}, {"filename": "/assets/audio/sfx/wrong.wav", "start": 12391587, "end": 12435731}, {"filename": "/assets/audio/sfx/zap_1.wav", "start": 12435731, "end": 12484285}, {"filename": "/assets/audio/sfx/zap_2.wav", "start": 12484285, "end": 12532839}, {"filename": "/assets/audio/sfx/zap_3.wav", "start": 12532839, "end": 12581393}, {"filename": "/assets/boards/gastrula.png", "start": 12581393, "end": 12684068}, {"filename": "/assets/boards/lobster.png", "start": 12684068, "end": 12738204}, {"filename": "/assets/boards/mush.png", "start": 12738204, "end": 12832220}, {"filename": "/assets/boards/para.png", "start": 12832220, "end": 12918894}, {"filename": "/assets/boards/phage.png", "start": 12918894, "end": 12987365}, {"filename": "/assets/boards/planaria.png", "start": 12987365, "end": 13016449}, {"filename": "/assets/data/lessons.json", "start": 13016449, "end": 13041972}, {"filename": "/assets/data/questions.json", "start": 13041972, "end": 13052728}, {"filename": "/assets/data/wing3.json", "start": 13052728, "end": 13077794}, {"filename": "/assets/data/wing4.json", "start": 13077794, "end": 13102627}, {"filename": "/assets/data/wing5.json", "start": 13102627, "end": 13128839}, {"filename": "/assets/data/wing6.json", "start": 13128839, "end": 13157846}, {"filename": "/assets/data/wing7.json", "start": 13157846, "end": 13184985}, {"filename": "/assets/data/wing8.json", "start": 13184985, "end": 13218334}, {"filename": "/assets/fonts/LICENSE.txt", "start": 13218334, "end": 13223542}, {"filename": "/assets/fonts/NotoNaskhArabic-Bold.ttf", "start": 13223542, "end": 13404734}, {"filename": "/assets/fonts/NotoNaskhArabic-Regular.ttf", "start": 13404734, "end": 13580526}, {"filename": "/assets/fonts/NotoSans-Bold.ttf", "start": 13580526, "end": 14096278}, {"filename": "/assets/fonts/NotoSans-Regular.ttf", "start": 14096278, "end": 14608950}, {"filename": "/assets/shaders/bloom.fs", "start": 14608950, "end": 14609963}, {"filename": "/assets/shaders/blur.fs", "start": 14609963, "end": 14610498}, {"filename": "/assets/shaders/common.glsl", "start": 14610498, "end": 14611569}, {"filename": "/assets/shaders/copy.fs", "start": 14611569, "end": 14611668}, {"filename": "/assets/shaders/final.fs", "start": 14611668, "end": 14613549}, {"filename": "/assets/shaders/fur.fs", "start": 14613549, "end": 14616297}, {"filename": "/assets/shaders/fxaa.fs", "start": 14616297, "end": 14617657}, {"filename": "/assets/shaders/gbuffer.fs", "start": 14617657, "end": 14621239}, {"filename": "/assets/shaders/gbuffer.vs", "start": 14621239, "end": 14622165}, {"filename": "/assets/shaders/glass.fs", "start": 14622165, "end": 14624012}, {"filename": "/assets/shaders/light.fs", "start": 14624012, "end": 14627221}, {"filename": "/assets/shaders/scene.glsl", "start": 14627221, "end": 14631443}, {"filename": "/assets/shaders/screen.vs", "start": 14631443, "end": 14631593}, {"filename": "/assets/shaders/shadow.fs", "start": 14631593, "end": 14631729}, {"filename": "/assets/shaders/shadow.vs", "start": 14631729, "end": 14631917}, {"filename": "/assets/shaders/sprite.fs", "start": 14631917, "end": 14632905}, {"filename": "/assets/shaders/sprite.vs", "start": 14632905, "end": 14633321}, {"filename": "/assets/shaders/ssao.fs", "start": 14633321, "end": 14634642}, {"filename": "/assets/shaders/ssr.fs", "start": 14634642, "end": 14637055}, {"filename": "/assets/shaders/volume.fs", "start": 14637055, "end": 14638950}, {"filename": "/assets/textures/blue_metal_plate/albedo.jpg", "start": 14638950, "end": 14707260}, {"filename": "/assets/textures/blue_metal_plate/arm.jpg", "start": 14707260, "end": 14801055}, {"filename": "/assets/textures/blue_metal_plate/normal.jpg", "start": 14801055, "end": 14842788}, {"filename": "/assets/textures/concrete_floor_worn_001/albedo.jpg", "start": 14842788, "end": 14951747}, {"filename": "/assets/textures/concrete_floor_worn_001/arm.jpg", "start": 14951747, "end": 15104666}, {"filename": "/assets/textures/concrete_floor_worn_001/normal.jpg", "start": 15104666, "end": 15208794}, {"filename": "/assets/textures/concrete_panels/albedo.jpg", "start": 15208794, "end": 15403570}, {"filename": "/assets/textures/concrete_panels/arm.jpg", "start": 15403570, "end": 15537518}, {"filename": "/assets/textures/concrete_panels/normal.jpg", "start": 15537518, "end": 15864489}, {"filename": "/assets/textures/concrete_wall_006/albedo.jpg", "start": 15864489, "end": 16050814}, {"filename": "/assets/textures/concrete_wall_006/arm.jpg", "start": 16050814, "end": 16373910}, {"filename": "/assets/textures/concrete_wall_006/normal.jpg", "start": 16373910, "end": 16834101}, {"filename": "/assets/textures/concrete_wall_008/albedo.jpg", "start": 16834101, "end": 16979941}, {"filename": "/assets/textures/concrete_wall_008/arm.jpg", "start": 16979941, "end": 17144015}, {"filename": "/assets/textures/concrete_wall_008/normal.jpg", "start": 17144015, "end": 17214633}, {"filename": "/assets/textures/corrugated_iron/albedo.jpg", "start": 17214633, "end": 17419046}, {"filename": "/assets/textures/corrugated_iron/arm.jpg", "start": 17419046, "end": 17546099}, {"filename": "/assets/textures/corrugated_iron/normal.jpg", "start": 17546099, "end": 17754447}, {"filename": "/assets/textures/damaged_concrete_floor/albedo.jpg", "start": 17754447, "end": 17891197}, {"filename": "/assets/textures/damaged_concrete_floor/arm.jpg", "start": 17891197, "end": 18054159}, {"filename": "/assets/textures/damaged_concrete_floor/normal.jpg", "start": 18054159, "end": 18171574}, {"filename": "/assets/textures/dark_wooden_planks/albedo.jpg", "start": 18171574, "end": 18349757}, {"filename": "/assets/textures/dark_wooden_planks/arm.jpg", "start": 18349757, "end": 18580174}, {"filename": "/assets/textures/dark_wooden_planks/normal.jpg", "start": 18580174, "end": 18743880}, {"filename": "/assets/textures/factory_wall/albedo.jpg", "start": 18743880, "end": 18852347}, {"filename": "/assets/textures/factory_wall/arm.jpg", "start": 18852347, "end": 19014764}, {"filename": "/assets/textures/factory_wall/normal.jpg", "start": 19014764, "end": 19139433}, {"filename": "/assets/textures/floor_tiles_06/albedo.jpg", "start": 19139433, "end": 19287806}, {"filename": "/assets/textures/floor_tiles_06/arm.jpg", "start": 19287806, "end": 19342677}, {"filename": "/assets/textures/floor_tiles_06/normal.jpg", "start": 19342677, "end": 19375881}, {"filename": "/assets/textures/green_metal_rust/albedo.jpg", "start": 19375881, "end": 19451435}, {"filename": "/assets/textures/green_metal_rust/arm.jpg", "start": 19451435, "end": 19560109}, {"filename": "/assets/textures/green_metal_rust/normal.jpg", "start": 19560109, "end": 19604200}, {"filename": "/assets/textures/herringbone_parquet/albedo.jpg", "start": 19604200, "end": 19815504}, {"filename": "/assets/textures/herringbone_parquet/arm.jpg", "start": 19815504, "end": 19925584}, {"filename": "/assets/textures/herringbone_parquet/normal.jpg", "start": 19925584, "end": 19973720}, {"filename": "/assets/textures/interior_tiles/albedo.jpg", "start": 19973720, "end": 20146870}, {"filename": "/assets/textures/interior_tiles/arm.jpg", "start": 20146870, "end": 20267228}, {"filename": "/assets/textures/interior_tiles/normal.jpg", "start": 20267228, "end": 20335029}, {"filename": "/assets/textures/long_white_tiles/albedo.jpg", "start": 20335029, "end": 20494407}, {"filename": "/assets/textures/long_white_tiles/arm.jpg", "start": 20494407, "end": 20662776}, {"filename": "/assets/textures/long_white_tiles/normal.jpg", "start": 20662776, "end": 20855975}, {"filename": "/assets/textures/metal_grate_rusty/albedo.jpg", "start": 20855975, "end": 21097102}, {"filename": "/assets/textures/metal_grate_rusty/arm.jpg", "start": 21097102, "end": 21427647}, {"filename": "/assets/textures/metal_grate_rusty/normal.jpg", "start": 21427647, "end": 21719042}, {"filename": "/assets/textures/metal_plate/albedo.jpg", "start": 21719042, "end": 21885851}, {"filename": "/assets/textures/metal_plate/arm.jpg", "start": 21885851, "end": 22263589}, {"filename": "/assets/textures/metal_plate/normal.jpg", "start": 22263589, "end": 22512563}, {"filename": "/assets/textures/metal_plate_02/albedo.jpg", "start": 22512563, "end": 22663025}, {"filename": "/assets/textures/metal_plate_02/arm.jpg", "start": 22663025, "end": 23073713}, {"filename": "/assets/textures/metal_plate_02/normal.jpg", "start": 23073713, "end": 23126880}, {"filename": "/assets/textures/old_linoleum_flooring_01/albedo.jpg", "start": 23126880, "end": 23287744}, {"filename": "/assets/textures/old_linoleum_flooring_01/arm.jpg", "start": 23287744, "end": 23395929}, {"filename": "/assets/textures/old_linoleum_flooring_01/normal.jpg", "start": 23395929, "end": 23447591}, {"filename": "/assets/textures/painted_concrete_02/albedo.jpg", "start": 23447591, "end": 23513849}, {"filename": "/assets/textures/painted_concrete_02/arm.jpg", "start": 23513849, "end": 23648839}, {"filename": "/assets/textures/painted_concrete_02/normal.jpg", "start": 23648839, "end": 23816180}, {"filename": "/assets/textures/rusty_metal_02/albedo.jpg", "start": 23816180, "end": 24034722}, {"filename": "/assets/textures/rusty_metal_02/arm.jpg", "start": 24034722, "end": 24187753}, {"filename": "/assets/textures/rusty_metal_02/normal.jpg", "start": 24187753, "end": 24363702}, {"filename": "/assets/textures/rusty_metal_sheet/albedo.jpg", "start": 24363702, "end": 24542513}, {"filename": "/assets/textures/rusty_metal_sheet/arm.jpg", "start": 24542513, "end": 24771824}, {"filename": "/assets/textures/rusty_metal_sheet/normal.jpg", "start": 24771824, "end": 24803509}, {"filename": "/assets/textures/rusty_painted_metal/albedo.jpg", "start": 24803509, "end": 24899810}, {"filename": "/assets/textures/rusty_painted_metal/arm.jpg", "start": 24899810, "end": 24989079}, {"filename": "/assets/textures/rusty_painted_metal/normal.jpg", "start": 24989079, "end": 25085472}, {"filename": "/assets/textures/wood_table_001/albedo.jpg", "start": 25085472, "end": 25288669}, {"filename": "/assets/textures/wood_table_001/arm.jpg", "start": 25288669, "end": 25503189}, {"filename": "/assets/textures/wood_table_001/normal.jpg", "start": 25503189, "end": 25547195}, {"filename": "/assets/textures/wooden_panels/albedo.jpg", "start": 25547195, "end": 25706463}, {"filename": "/assets/textures/wooden_panels/arm.jpg", "start": 25706463, "end": 25919025}, {"filename": "/assets/textures/wooden_panels/normal.jpg", "start": 25919025, "end": 26046627}, {"filename": "/assets/textures/worn_plaster_wall/albedo.jpg", "start": 26046627, "end": 26257781}, {"filename": "/assets/textures/worn_plaster_wall/arm.jpg", "start": 26257781, "end": 26334946}, {"filename": "/assets/textures/worn_plaster_wall/normal.jpg", "start": 26334946, "end": 26504249}, {"filename": "/assets/textures/worn_tile_floor/albedo.jpg", "start": 26504249, "end": 26762289}, {"filename": "/assets/textures/worn_tile_floor/arm.jpg", "start": 26762289, "end": 27052188}, {"filename": "/assets/textures/worn_tile_floor/normal.jpg", "start": 27052188, "end": 27153302}, {"filename": "/assets/textures/yellow_plaster/albedo.jpg", "start": 27153302, "end": 27303898}, {"filename": "/assets/textures/yellow_plaster/arm.jpg", "start": 27303898, "end": 27417367}, {"filename": "/assets/textures/yellow_plaster/normal.jpg", "start": 27417367, "end": 27616998}, {"filename": "/voice_script.csv", "start": 27616998, "end": 27681626}], "remote_package_size": 27681626});

  })();
