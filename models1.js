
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
      var PACKAGE_NAME = 'models1.data';
      var REMOTE_PACKAGE_BASE = 'models1.data';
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
Module['FS_createPath']("/assets", "models", true, true);
Module['FS_createPath']("/assets/models", "Barrel_01", true, true);
Module['FS_createPath']("/assets/models/Barrel_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "Barrel_02", true, true);
Module['FS_createPath']("/assets/models/Barrel_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "GothicCabinet_01", true, true);
Module['FS_createPath']("/assets/models/GothicCabinet_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "Lantern_01", true, true);
Module['FS_createPath']("/assets/models/Lantern_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "SchoolChair_01", true, true);
Module['FS_createPath']("/assets/models/SchoolChair_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "Shelf_01", true, true);
Module['FS_createPath']("/assets/models/Shelf_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "Sofa_01", true, true);
Module['FS_createPath']("/assets/models/Sofa_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "Television_01", true, true);
Module['FS_createPath']("/assets/models/Television_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "WetFloorSign_01", true, true);
Module['FS_createPath']("/assets/models/WetFloorSign_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "WoodenTable_01", true, true);
Module['FS_createPath']("/assets/models/WoodenTable_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "WoodenTable_02", true, true);
Module['FS_createPath']("/assets/models/WoodenTable_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "anthurium_botany_01", true, true);
Module['FS_createPath']("/assets/models/anthurium_botany_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "barrel_03", true, true);
Module['FS_createPath']("/assets/models/barrel_03", "textures", true, true);
Module['FS_createPath']("/assets/models", "binder_notebook", true, true);
Module['FS_createPath']("/assets/models/binder_notebook", "textures", true, true);
Module['FS_createPath']("/assets/models", "book_encyclopedia_set_01", true, true);
Module['FS_createPath']("/assets/models/book_encyclopedia_set_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "bronze_shark_statue", true, true);
Module['FS_createPath']("/assets/models/bronze_shark_statue", "textures", true, true);
Module['FS_createPath']("/assets/models", "bunsen_burner", true, true);
Module['FS_createPath']("/assets/models/bunsen_burner", "textures", true, true);
Module['FS_createPath']("/assets/models", "caged_hanging_light", true, true);
Module['FS_createPath']("/assets/models/caged_hanging_light", "textures", true, true);
Module['FS_createPath']("/assets/models", "cardboard_box_01", true, true);
Module['FS_createPath']("/assets/models/cardboard_box_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "chemistry_set", true, true);
Module['FS_createPath']("/assets/models/chemistry_set", "textures", true, true);
Module['FS_createPath']("/assets/models", "classic_laptop", true, true);
Module['FS_createPath']("/assets/models/classic_laptop", "textures", true, true);
Module['FS_createPath']("/assets/models", "clipboard", true, true);
Module['FS_createPath']("/assets/models/clipboard", "textures", true, true);
Module['FS_createPath']("/assets/models", "concrete_cat_statue", true, true);
Module['FS_createPath']("/assets/models/concrete_cat_statue", "textures", true, true);
Module['FS_createPath']("/assets/models", "desk_lamp_arm_01", true, true);
Module['FS_createPath']("/assets/models/desk_lamp_arm_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "fern_02", true, true);
Module['FS_createPath']("/assets/models/fern_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "fire_alarm", true, true);
Module['FS_createPath']("/assets/models/fire_alarm", "textures", true, true);
Module['FS_createPath']("/assets/models", "food_apple_01", true, true);
Module['FS_createPath']("/assets/models/food_apple_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "hand_truck", true, true);
Module['FS_createPath']("/assets/models/hand_truck", "textures", true, true);
Module['FS_createPath']("/assets/models", "hanging_industrial_lamp", true, true);
Module['FS_createPath']("/assets/models/hanging_industrial_lamp", "textures", true, true);
Module['FS_createPath']("/assets/models", "industrial_microscope", true, true);
Module['FS_createPath']("/assets/models/industrial_microscope", "textures", true, true);
Module['FS_createPath']("/assets/models", "industrial_wall_lamp", true, true);
Module['FS_createPath']("/assets/models/industrial_wall_lamp", "textures", true, true);
Module['FS_createPath']("/assets/models", "korean_fire_extinguisher_01", true, true);
Module['FS_createPath']("/assets/models/korean_fire_extinguisher_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "magnifying_glass_01", true, true);
Module['FS_createPath']("/assets/models/magnifying_glass_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "marble_bust_01", true, true);
Module['FS_createPath']("/assets/models/marble_bust_01", "textures", true, true);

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
          Module['removeRunDependency']('datafile_models1.data');
      }
      Module['addRunDependency']('datafile_models1.data');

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
    loadPackage({"files": [{"filename": "/assets/models/Barrel_01/Barrel_01.bin", "start": 0, "end": 81756}, {"filename": "/assets/models/Barrel_01/Barrel_01.gltf", "start": 81756, "end": 84467}, {"filename": "/assets/models/Barrel_01/textures/Barrel_01_explosive_arm_1k.jpg", "start": 84467, "end": 328061}, {"filename": "/assets/models/Barrel_01/textures/Barrel_01_explosive_diff_1k.jpg", "start": 328061, "end": 504390}, {"filename": "/assets/models/Barrel_01/textures/Barrel_01_explosive_nor_gl_1k.jpg", "start": 504390, "end": 689968}, {"filename": "/assets/models/Barrel_02/Barrel_02.bin", "start": 689968, "end": 767408}, {"filename": "/assets/models/Barrel_02/Barrel_02.gltf", "start": 767408, "end": 770047}, {"filename": "/assets/models/Barrel_02/textures/Barrel_02_arm_1k.jpg", "start": 770047, "end": 936662}, {"filename": "/assets/models/Barrel_02/textures/Barrel_02_diff_1k.jpg", "start": 936662, "end": 1006065}, {"filename": "/assets/models/Barrel_02/textures/Barrel_02_nor_gl_1k.jpg", "start": 1006065, "end": 1106884}, {"filename": "/assets/models/GothicCabinet_01/GothicCabinet_01.bin", "start": 1106884, "end": 1593416}, {"filename": "/assets/models/GothicCabinet_01/GothicCabinet_01.gltf", "start": 1593416, "end": 1602384}, {"filename": "/assets/models/GothicCabinet_01/textures/GothicCabinet_01_arm_1k.jpg", "start": 1602384, "end": 1816016}, {"filename": "/assets/models/GothicCabinet_01/textures/GothicCabinet_01_diff_1k.jpg", "start": 1816016, "end": 1948418}, {"filename": "/assets/models/GothicCabinet_01/textures/GothicCabinet_01_nor_gl_1k.jpg", "start": 1948418, "end": 2118388}, {"filename": "/assets/models/Lantern_01/Lantern_01.bin", "start": 2118388, "end": 2983240}, {"filename": "/assets/models/Lantern_01/Lantern_01.gltf", "start": 2983240, "end": 2988106}, {"filename": "/assets/models/Lantern_01/textures/Lantern_01_brass_arm_1k.jpg", "start": 2988106, "end": 3079952}, {"filename": "/assets/models/Lantern_01/textures/Lantern_01_brass_diff_1k.jpg", "start": 3079952, "end": 3128837}, {"filename": "/assets/models/Lantern_01/textures/Lantern_01_brass_nor_gl_1k.jpg", "start": 3128837, "end": 3189952}, {"filename": "/assets/models/SchoolChair_01/SchoolChair_01.bin", "start": 3189952, "end": 3324864}, {"filename": "/assets/models/SchoolChair_01/SchoolChair_01.gltf", "start": 3324864, "end": 3327559}, {"filename": "/assets/models/SchoolChair_01/textures/SchoolChair_01_arm_1k.jpg", "start": 3327559, "end": 3432553}, {"filename": "/assets/models/SchoolChair_01/textures/SchoolChair_01_diff_1k.jpg", "start": 3432553, "end": 3479367}, {"filename": "/assets/models/SchoolChair_01/textures/SchoolChair_01_nor_gl_1k.jpg", "start": 3479367, "end": 3668899}, {"filename": "/assets/models/Shelf_01/Shelf_01.bin", "start": 3668899, "end": 3681575}, {"filename": "/assets/models/Shelf_01/Shelf_01.gltf", "start": 3681575, "end": 3684192}, {"filename": "/assets/models/Shelf_01/textures/Shelf_01_arm_1k.jpg", "start": 3684192, "end": 3889734}, {"filename": "/assets/models/Shelf_01/textures/Shelf_01_diff_1k.jpg", "start": 3889734, "end": 4039389}, {"filename": "/assets/models/Shelf_01/textures/Shelf_01_nor_gl_1k.jpg", "start": 4039389, "end": 4270782}, {"filename": "/assets/models/Sofa_01/Sofa_01.bin", "start": 4270782, "end": 4382046}, {"filename": "/assets/models/Sofa_01/Sofa_01.gltf", "start": 4382046, "end": 4384682}, {"filename": "/assets/models/Sofa_01/textures/Sofa_01_arm_1k.jpg", "start": 4384682, "end": 4499275}, {"filename": "/assets/models/Sofa_01/textures/Sofa_01_diff_1k.jpg", "start": 4499275, "end": 4625398}, {"filename": "/assets/models/Sofa_01/textures/Sofa_01_nor_gl_1k.jpg", "start": 4625398, "end": 4779915}, {"filename": "/assets/models/Television_01/Television_01.bin", "start": 4779915, "end": 4870463}, {"filename": "/assets/models/Television_01/Television_01.gltf", "start": 4870463, "end": 4873396}, {"filename": "/assets/models/Television_01/textures/Television_01_arm_1k.jpg", "start": 4873396, "end": 5064170}, {"filename": "/assets/models/Television_01/textures/Television_01_diff_1k.jpg", "start": 5064170, "end": 5161190}, {"filename": "/assets/models/Television_01/textures/Television_01_nor_gl_1k.jpg", "start": 5161190, "end": 5305998}, {"filename": "/assets/models/WetFloorSign_01/WetFloorSign_01.bin", "start": 5305998, "end": 5315494}, {"filename": "/assets/models/WetFloorSign_01/WetFloorSign_01.gltf", "start": 5315494, "end": 5318182}, {"filename": "/assets/models/WetFloorSign_01/textures/WetFloorSign_01_arm_1k.jpg", "start": 5318182, "end": 5372895}, {"filename": "/assets/models/WetFloorSign_01/textures/WetFloorSign_01_diff_1k.jpg", "start": 5372895, "end": 5384689}, {"filename": "/assets/models/WetFloorSign_01/textures/WetFloorSign_01_nor_gl_1k.jpg", "start": 5384689, "end": 5428971}, {"filename": "/assets/models/WoodenTable_01/WoodenTable_01.bin", "start": 5428971, "end": 5471035}, {"filename": "/assets/models/WoodenTable_01/WoodenTable_01.gltf", "start": 5471035, "end": 5473723}, {"filename": "/assets/models/WoodenTable_01/textures/WoodenTable_01_arm_1k.jpg", "start": 5473723, "end": 5671822}, {"filename": "/assets/models/WoodenTable_01/textures/WoodenTable_01_diff_1k.jpg", "start": 5671822, "end": 5829133}, {"filename": "/assets/models/WoodenTable_01/textures/WoodenTable_01_nor_gl_1k.jpg", "start": 5829133, "end": 5980483}, {"filename": "/assets/models/WoodenTable_02/WoodenTable_02.bin", "start": 5980483, "end": 6030047}, {"filename": "/assets/models/WoodenTable_02/WoodenTable_02.gltf", "start": 6030047, "end": 6032739}, {"filename": "/assets/models/WoodenTable_02/textures/WoodenTable_02_arm_1k.jpg", "start": 6032739, "end": 6103849}, {"filename": "/assets/models/WoodenTable_02/textures/WoodenTable_02_diff_1k.jpg", "start": 6103849, "end": 6154808}, {"filename": "/assets/models/WoodenTable_02/textures/WoodenTable_02_nor_gl_1k.jpg", "start": 6154808, "end": 6224337}, {"filename": "/assets/models/anthurium_botany_01/anthurium_botany_01.bin", "start": 6224337, "end": 7968593}, {"filename": "/assets/models/anthurium_botany_01/anthurium_botany_01.gltf", "start": 7968593, "end": 7979268}, {"filename": "/assets/models/anthurium_botany_01/textures/anthurium_botany_01_arm_1k.jpg", "start": 7979268, "end": 8154487}, {"filename": "/assets/models/anthurium_botany_01/textures/anthurium_botany_01_diff_1k.jpg", "start": 8154487, "end": 8259262}, {"filename": "/assets/models/anthurium_botany_01/textures/anthurium_botany_01_nor_gl_1k.jpg", "start": 8259262, "end": 8425230}, {"filename": "/assets/models/barrel_03/barrel_03.bin", "start": 8425230, "end": 8470102}, {"filename": "/assets/models/barrel_03/barrel_03.gltf", "start": 8470102, "end": 8472740}, {"filename": "/assets/models/barrel_03/textures/barrel_03_arm_1k.jpg", "start": 8472740, "end": 8722662}, {"filename": "/assets/models/barrel_03/textures/barrel_03_diff_1k.jpg", "start": 8722662, "end": 8869361}, {"filename": "/assets/models/barrel_03/textures/barrel_03_nor_gl_1k.jpg", "start": 8869361, "end": 8996068}, {"filename": "/assets/models/binder_notebook/binder_notebook.bin", "start": 8996068, "end": 9521556}, {"filename": "/assets/models/binder_notebook/binder_notebook.gltf", "start": 9521556, "end": 9525865}, {"filename": "/assets/models/binder_notebook/textures/binder_notebook_arm_1k.jpg", "start": 9525865, "end": 9588261}, {"filename": "/assets/models/binder_notebook/textures/binder_notebook_diff_1k.jpg", "start": 9588261, "end": 9637233}, {"filename": "/assets/models/binder_notebook/textures/binder_notebook_nor_gl_1k.jpg", "start": 9637233, "end": 9661184}, {"filename": "/assets/models/book_encyclopedia_set_01/book_encyclopedia_set_01.bin", "start": 9661184, "end": 12209116}, {"filename": "/assets/models/book_encyclopedia_set_01/book_encyclopedia_set_01.gltf", "start": 12209116, "end": 12264127}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_cover_arm_1k.jpg", "start": 12264127, "end": 12454124}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_cover_diff_1k.jpg", "start": 12454124, "end": 12575911}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_cover_nor_gl_1k.jpg", "start": 12575911, "end": 12592083}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_paper_diff_1k.jpg", "start": 12592083, "end": 12684696}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_paper_nor_gl_1k.jpg", "start": 12684696, "end": 12878086}, {"filename": "/assets/models/book_encyclopedia_set_01/textures/book_encyclopedia_set_01_paper_roughness_1k.jpg", "start": 12878086, "end": 12882342}, {"filename": "/assets/models/bronze_shark_statue/bronze_shark_statue.bin", "start": 12882342, "end": 13071178}, {"filename": "/assets/models/bronze_shark_statue/bronze_shark_statue.gltf", "start": 13071178, "end": 13074292}, {"filename": "/assets/models/bronze_shark_statue/textures/bronze_shark_statue_arm_1k.jpg", "start": 13074292, "end": 13149529}, {"filename": "/assets/models/bronze_shark_statue/textures/bronze_shark_statue_diff_1k.jpg", "start": 13149529, "end": 13202293}, {"filename": "/assets/models/bronze_shark_statue/textures/bronze_shark_statue_nor_gl_1k.jpg", "start": 13202293, "end": 13264951}, {"filename": "/assets/models/bunsen_burner/bunsen_burner.bin", "start": 13264951, "end": 13533827}, {"filename": "/assets/models/bunsen_burner/bunsen_burner.gltf", "start": 13533827, "end": 13538009}, {"filename": "/assets/models/bunsen_burner/textures/bunsen_burner_arm_1k.jpg", "start": 13538009, "end": 13627103}, {"filename": "/assets/models/bunsen_burner/textures/bunsen_burner_diff_1k.jpg", "start": 13627103, "end": 13677684}, {"filename": "/assets/models/bunsen_burner/textures/bunsen_burner_nor_gl_1k.jpg", "start": 13677684, "end": 13724904}, {"filename": "/assets/models/caged_hanging_light/caged_hanging_light.bin", "start": 13724904, "end": 14435960}, {"filename": "/assets/models/caged_hanging_light/caged_hanging_light.gltf", "start": 14435960, "end": 14439058}, {"filename": "/assets/models/caged_hanging_light/textures/caged_hanging_light_arm_1k.jpg", "start": 14439058, "end": 14826614}, {"filename": "/assets/models/caged_hanging_light/textures/caged_hanging_light_diff_1k.jpg", "start": 14826614, "end": 14983500}, {"filename": "/assets/models/caged_hanging_light/textures/caged_hanging_light_emissive_1k.jpg", "start": 14983500, "end": 15006538}, {"filename": "/assets/models/caged_hanging_light/textures/caged_hanging_light_nor_gl_1k.jpg", "start": 15006538, "end": 15272320}, {"filename": "/assets/models/cardboard_box_01/cardboard_box_01.bin", "start": 15272320, "end": 15654256}, {"filename": "/assets/models/cardboard_box_01/cardboard_box_01.gltf", "start": 15654256, "end": 15657159}, {"filename": "/assets/models/cardboard_box_01/textures/cardboard_box_01_arm_1k.jpg", "start": 15657159, "end": 15775150}, {"filename": "/assets/models/cardboard_box_01/textures/cardboard_box_01_diff_1k.jpg", "start": 15775150, "end": 15917017}, {"filename": "/assets/models/cardboard_box_01/textures/cardboard_box_01_nor_gl_1k.jpg", "start": 15917017, "end": 16220974}, {"filename": "/assets/models/chemistry_set/chemistry_set.bin", "start": 16220974, "end": 17402530}, {"filename": "/assets/models/chemistry_set/chemistry_set.gltf", "start": 17402530, "end": 17482507}, {"filename": "/assets/models/chemistry_set/textures/chemistry_set_arm_1k.jpg", "start": 17482507, "end": 17845455}, {"filename": "/assets/models/chemistry_set/textures/chemistry_set_diff_1k.jpg", "start": 17845455, "end": 18009785}, {"filename": "/assets/models/chemistry_set/textures/chemistry_set_nor_gl_1k.jpg", "start": 18009785, "end": 18157631}, {"filename": "/assets/models/classic_laptop/classic_laptop.bin", "start": 18157631, "end": 18666155}, {"filename": "/assets/models/classic_laptop/classic_laptop.gltf", "start": 18666155, "end": 18673651}, {"filename": "/assets/models/classic_laptop/textures/classic_laptop_arm_1k.jpg", "start": 18673651, "end": 18767343}, {"filename": "/assets/models/classic_laptop/textures/classic_laptop_diff_1k.jpg", "start": 18767343, "end": 18833215}, {"filename": "/assets/models/classic_laptop/textures/classic_laptop_nor_gl_1k.jpg", "start": 18833215, "end": 18900222}, {"filename": "/assets/models/clipboard/clipboard.bin", "start": 18900222, "end": 19084734}, {"filename": "/assets/models/clipboard/clipboard.gltf", "start": 19084734, "end": 19087472}, {"filename": "/assets/models/clipboard/textures/clipboard_arm_1k.jpg", "start": 19087472, "end": 19147076}, {"filename": "/assets/models/clipboard/textures/clipboard_diff_1k.jpg", "start": 19147076, "end": 19194634}, {"filename": "/assets/models/clipboard/textures/clipboard_nor_gl_1k.jpg", "start": 19194634, "end": 19221202}, {"filename": "/assets/models/concrete_cat_statue/concrete_cat_statue.bin", "start": 19221202, "end": 19512518}, {"filename": "/assets/models/concrete_cat_statue/concrete_cat_statue.gltf", "start": 19512518, "end": 19515371}, {"filename": "/assets/models/concrete_cat_statue/textures/concrete_cat_statue_arm_1k.jpg", "start": 19515371, "end": 19593223}, {"filename": "/assets/models/concrete_cat_statue/textures/concrete_cat_statue_diff_1k.jpg", "start": 19593223, "end": 19682544}, {"filename": "/assets/models/concrete_cat_statue/textures/concrete_cat_statue_nor_gl_1k.jpg", "start": 19682544, "end": 19800005}, {"filename": "/assets/models/desk_lamp_arm_01/desk_lamp_arm_01.bin", "start": 19800005, "end": 20536809}, {"filename": "/assets/models/desk_lamp_arm_01/desk_lamp_arm_01.gltf", "start": 20536809, "end": 20541262}, {"filename": "/assets/models/desk_lamp_arm_01/textures/desk_lamp_arm_01_arm_1k.jpg", "start": 20541262, "end": 20633976}, {"filename": "/assets/models/desk_lamp_arm_01/textures/desk_lamp_arm_01_diff_1k.jpg", "start": 20633976, "end": 20719231}, {"filename": "/assets/models/desk_lamp_arm_01/textures/desk_lamp_arm_01_nor_gl_1k.jpg", "start": 20719231, "end": 20793469}, {"filename": "/assets/models/fern_02/fern_02.bin", "start": 20793469, "end": 20969645}, {"filename": "/assets/models/fern_02/fern_02.gltf", "start": 20969645, "end": 20976544}, {"filename": "/assets/models/fern_02/textures/fern_02_arm_1k.jpg", "start": 20976544, "end": 21098413}, {"filename": "/assets/models/fern_02/textures/fern_02_diff_1k.jpg", "start": 21098413, "end": 21176852}, {"filename": "/assets/models/fern_02/textures/fern_02_nor_gl_1k.jpg", "start": 21176852, "end": 21306218}, {"filename": "/assets/models/fire_alarm/fire_alarm.bin", "start": 21306218, "end": 21418290}, {"filename": "/assets/models/fire_alarm/fire_alarm.gltf", "start": 21418290, "end": 21422554}, {"filename": "/assets/models/fire_alarm/textures/fire_alarm_arm_1k.jpg", "start": 21422554, "end": 21498018}, {"filename": "/assets/models/fire_alarm/textures/fire_alarm_diff_1k.jpg", "start": 21498018, "end": 21567889}, {"filename": "/assets/models/fire_alarm/textures/fire_alarm_nor_gl_1k.jpg", "start": 21567889, "end": 21632318}, {"filename": "/assets/models/food_apple_01/food_apple_01.bin", "start": 21632318, "end": 21802998}, {"filename": "/assets/models/food_apple_01/food_apple_01.gltf", "start": 21802998, "end": 21805703}, {"filename": "/assets/models/food_apple_01/textures/food_apple_01_diff_1k.jpg", "start": 21805703, "end": 21866171}, {"filename": "/assets/models/food_apple_01/textures/food_apple_01_nor_gl_1k.jpg", "start": 21866171, "end": 21889113}, {"filename": "/assets/models/food_apple_01/textures/food_apple_01_rough_1k.jpg", "start": 21889113, "end": 21911499}, {"filename": "/assets/models/hand_truck/hand_truck.bin", "start": 21911499, "end": 22447203}, {"filename": "/assets/models/hand_truck/hand_truck.gltf", "start": 22447203, "end": 22449957}, {"filename": "/assets/models/hand_truck/textures/hand_truck_arm_1k.jpg", "start": 22449957, "end": 22787365}, {"filename": "/assets/models/hand_truck/textures/hand_truck_diff_1k.jpg", "start": 22787365, "end": 23014213}, {"filename": "/assets/models/hand_truck/textures/hand_truck_nor_gl_1k.jpg", "start": 23014213, "end": 23331364}, {"filename": "/assets/models/hanging_industrial_lamp/hanging_industrial_lamp.bin", "start": 23331364, "end": 23675616}, {"filename": "/assets/models/hanging_industrial_lamp/hanging_industrial_lamp.gltf", "start": 23675616, "end": 23681052}, {"filename": "/assets/models/hanging_industrial_lamp/textures/hanging_industrial_lamp_arm_1k.jpg", "start": 23681052, "end": 23992376}, {"filename": "/assets/models/hanging_industrial_lamp/textures/hanging_industrial_lamp_diff_1k.jpg", "start": 23992376, "end": 24174247}, {"filename": "/assets/models/hanging_industrial_lamp/textures/hanging_industrial_lamp_emissive_1k.jpg", "start": 24174247, "end": 24188546}, {"filename": "/assets/models/hanging_industrial_lamp/textures/hanging_industrial_lamp_glass_nor_gl_1k.jpg", "start": 24188546, "end": 24321289}, {"filename": "/assets/models/hanging_industrial_lamp/textures/hanging_industrial_lamp_nor_gl_1k.jpg", "start": 24321289, "end": 24583313}, {"filename": "/assets/models/industrial_microscope/industrial_microscope.bin", "start": 24583313, "end": 25185717}, {"filename": "/assets/models/industrial_microscope/industrial_microscope.gltf", "start": 25185717, "end": 25189987}, {"filename": "/assets/models/industrial_microscope/textures/industrial_microscope_arm_1k.jpg", "start": 25189987, "end": 25493775}, {"filename": "/assets/models/industrial_microscope/textures/industrial_microscope_diff_1k.jpg", "start": 25493775, "end": 25652505}, {"filename": "/assets/models/industrial_microscope/textures/industrial_microscope_nor_gl_1k.jpg", "start": 25652505, "end": 25876024}, {"filename": "/assets/models/industrial_wall_lamp/industrial_wall_lamp.bin", "start": 25876024, "end": 26017516}, {"filename": "/assets/models/industrial_wall_lamp/industrial_wall_lamp.gltf", "start": 26017516, "end": 26023316}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_arm_1k.jpg", "start": 26023316, "end": 26111202}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_diff_1k.jpg", "start": 26111202, "end": 26164612}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_emissive_1k.jpg", "start": 26164612, "end": 26172217}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_glass_arm_1k.jpg", "start": 26172217, "end": 26230736}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_glass_diff_1k.jpg", "start": 26230736, "end": 26257242}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_glass_nor_gl_1k.jpg", "start": 26257242, "end": 26306936}, {"filename": "/assets/models/industrial_wall_lamp/textures/industrial_wall_lamp_nor_gl_1k.jpg", "start": 26306936, "end": 26367178}, {"filename": "/assets/models/korean_fire_extinguisher_01/korean_fire_extinguisher_01.bin", "start": 26367178, "end": 26646658}, {"filename": "/assets/models/korean_fire_extinguisher_01/korean_fire_extinguisher_01.gltf", "start": 26646658, "end": 26654108}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_body_arm_1k.jpg", "start": 26654108, "end": 26737622}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_body_diff_1k.jpg", "start": 26737622, "end": 26784951}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_body_nor_gl_1k.jpg", "start": 26784951, "end": 26826997}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_glass_arm_1k.jpg", "start": 26826997, "end": 26853292}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_glass_diff_1k.jpg", "start": 26853292, "end": 26904989}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_glass_nor_gl_1k.jpg", "start": 26904989, "end": 26922257}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_paper_arm_1k.jpg", "start": 26922257, "end": 26986098}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_paper_diff_1k.jpg", "start": 26986098, "end": 27038388}, {"filename": "/assets/models/korean_fire_extinguisher_01/textures/korean_fire_extinguisher_01_paper_nor_gl_1k.jpg", "start": 27038388, "end": 27095932}, {"filename": "/assets/models/magnifying_glass_01/magnifying_glass_01.bin", "start": 27095932, "end": 27277964}, {"filename": "/assets/models/magnifying_glass_01/magnifying_glass_01.gltf", "start": 27277964, "end": 27282893}, {"filename": "/assets/models/magnifying_glass_01/textures/magnifying_glass_01_arm_1k.jpg", "start": 27282893, "end": 27335951}, {"filename": "/assets/models/magnifying_glass_01/textures/magnifying_glass_01_diff_1k.jpg", "start": 27335951, "end": 27353813}, {"filename": "/assets/models/magnifying_glass_01/textures/magnifying_glass_01_nor_gl_1k.jpg", "start": 27353813, "end": 27359483}, {"filename": "/assets/models/magnifying_glass_01/textures/magnifying_glass_01_rough_1k.jpg", "start": 27359483, "end": 27390535}, {"filename": "/assets/models/marble_bust_01/marble_bust_01.bin", "start": 27390535, "end": 27807143}, {"filename": "/assets/models/marble_bust_01/marble_bust_01.gltf", "start": 27807143, "end": 27809936}, {"filename": "/assets/models/marble_bust_01/textures/marble_bust_01_diff_1k.jpg", "start": 27809936, "end": 27967786}, {"filename": "/assets/models/marble_bust_01/textures/marble_bust_01_nor_gl_1k.jpg", "start": 27967786, "end": 28092413}, {"filename": "/assets/models/marble_bust_01/textures/marble_bust_01_rough_1k.jpg", "start": 28092413, "end": 28284620}], "remote_package_size": 28284620});

  })();
