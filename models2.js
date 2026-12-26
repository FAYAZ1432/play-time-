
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
      var PACKAGE_NAME = 'models2.data';
      var REMOTE_PACKAGE_BASE = 'models2.data';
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
Module['FS_createPath']("/assets/models", "medical_box", true, true);
Module['FS_createPath']("/assets/models/medical_box", "textures", true, true);
Module['FS_createPath']("/assets/models", "metal_office_desk", true, true);
Module['FS_createPath']("/assets/models/metal_office_desk", "textures", true, true);
Module['FS_createPath']("/assets/models", "metal_stool_01", true, true);
Module['FS_createPath']("/assets/models/metal_stool_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "metal_trash_can", true, true);
Module['FS_createPath']("/assets/models/metal_trash_can", "textures", true, true);
Module['FS_createPath']("/assets/models", "modern_ceiling_lamp_01", true, true);
Module['FS_createPath']("/assets/models/modern_ceiling_lamp_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "modular_airduct_rectangular_01", true, true);
Module['FS_createPath']("/assets/models/modular_airduct_rectangular_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "modular_industrial_pipes_01", true, true);
Module['FS_createPath']("/assets/models/modular_industrial_pipes_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "moon_rock_02", true, true);
Module['FS_createPath']("/assets/models/moon_rock_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "mounted_fluorescent_lights", true, true);
Module['FS_createPath']("/assets/models/mounted_fluorescent_lights", "textures", true, true);
Module['FS_createPath']("/assets/models", "old_military_crate", true, true);
Module['FS_createPath']("/assets/models/old_military_crate", "textures", true, true);
Module['FS_createPath']("/assets/models", "painted_wooden_bench", true, true);
Module['FS_createPath']("/assets/models/painted_wooden_bench", "textures", true, true);
Module['FS_createPath']("/assets/models", "painted_wooden_chair_01", true, true);
Module['FS_createPath']("/assets/models/painted_wooden_chair_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "plastic_crate_02", true, true);
Module['FS_createPath']("/assets/models/plastic_crate_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "portable_generator", true, true);
Module['FS_createPath']("/assets/models/portable_generator", "textures", true, true);
Module['FS_createPath']("/assets/models", "potted_plant_04", true, true);
Module['FS_createPath']("/assets/models/potted_plant_04", "textures", true, true);
Module['FS_createPath']("/assets/models", "power_box_01", true, true);
Module['FS_createPath']("/assets/models/power_box_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "projector_screen", true, true);
Module['FS_createPath']("/assets/models/projector_screen", "textures", true, true);
Module['FS_createPath']("/assets/models", "propane_tank", true, true);
Module['FS_createPath']("/assets/models/propane_tank", "textures", true, true);
Module['FS_createPath']("/assets/models", "rollershutter_door", true, true);
Module['FS_createPath']("/assets/models/rollershutter_door", "textures", true, true);
Module['FS_createPath']("/assets/models", "round_wooden_table_01", true, true);
Module['FS_createPath']("/assets/models/round_wooden_table_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "security_camera_01", true, true);
Module['FS_createPath']("/assets/models/security_camera_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "standing_chalkboard_01", true, true);
Module['FS_createPath']("/assets/models/standing_chalkboard_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "steel_frame_shelves_01", true, true);
Module['FS_createPath']("/assets/models/steel_frame_shelves_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "television_02", true, true);
Module['FS_createPath']("/assets/models/television_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "tool_cart", true, true);
Module['FS_createPath']("/assets/models/tool_cart", "textures", true, true);
Module['FS_createPath']("/assets/models", "trashbag", true, true);
Module['FS_createPath']("/assets/models/trashbag", "textures", true, true);
Module['FS_createPath']("/assets/models", "utility_box_01", true, true);
Module['FS_createPath']("/assets/models/utility_box_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "utility_box_02", true, true);
Module['FS_createPath']("/assets/models/utility_box_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "vintage_microscope", true, true);
Module['FS_createPath']("/assets/models/vintage_microscope", "textures", true, true);
Module['FS_createPath']("/assets/models", "vintage_radio_transceiver", true, true);
Module['FS_createPath']("/assets/models/vintage_radio_transceiver", "textures", true, true);
Module['FS_createPath']("/assets/models", "wall_clock", true, true);
Module['FS_createPath']("/assets/models/wall_clock", "textures", true, true);
Module['FS_createPath']("/assets/models", "wooden_bookshelf_worn", true, true);
Module['FS_createPath']("/assets/models/wooden_bookshelf_worn", "textures", true, true);
Module['FS_createPath']("/assets/models", "wooden_crate_01", true, true);
Module['FS_createPath']("/assets/models/wooden_crate_01", "textures", true, true);
Module['FS_createPath']("/assets/models", "wooden_crate_02", true, true);
Module['FS_createPath']("/assets/models/wooden_crate_02", "textures", true, true);
Module['FS_createPath']("/assets/models", "worn_metal_rack", true, true);
Module['FS_createPath']("/assets/models/worn_metal_rack", "textures", true, true);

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
          Module['removeRunDependency']('datafile_models2.data');
      }
      Module['addRunDependency']('datafile_models2.data');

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
    loadPackage({"files": [{"filename": "/assets/models/medical_box/medical_box.bin", "start": 0, "end": 127972}, {"filename": "/assets/models/medical_box/medical_box.gltf", "start": 127972, "end": 136792}, {"filename": "/assets/models/medical_box/textures/medical_box_arm_1k.jpg", "start": 136792, "end": 223631}, {"filename": "/assets/models/medical_box/textures/medical_box_diff_1k.jpg", "start": 223631, "end": 290964}, {"filename": "/assets/models/medical_box/textures/medical_box_nor_gl_1k.jpg", "start": 290964, "end": 333242}, {"filename": "/assets/models/metal_office_desk/metal_office_desk.bin", "start": 333242, "end": 562942}, {"filename": "/assets/models/metal_office_desk/metal_office_desk.gltf", "start": 562942, "end": 576452}, {"filename": "/assets/models/metal_office_desk/textures/metal_office_desk_arm_1k.jpg", "start": 576452, "end": 832071}, {"filename": "/assets/models/metal_office_desk/textures/metal_office_desk_diff_1k.jpg", "start": 832071, "end": 957683}, {"filename": "/assets/models/metal_office_desk/textures/metal_office_desk_nor_gl_1k.jpg", "start": 957683, "end": 1043960}, {"filename": "/assets/models/metal_stool_01/metal_stool_01.bin", "start": 1043960, "end": 1260300}, {"filename": "/assets/models/metal_stool_01/metal_stool_01.gltf", "start": 1260300, "end": 1263090}, {"filename": "/assets/models/metal_stool_01/textures/metal_stool_01_arm_1k.jpg", "start": 1263090, "end": 1350030}, {"filename": "/assets/models/metal_stool_01/textures/metal_stool_01_diff_1k.jpg", "start": 1350030, "end": 1412056}, {"filename": "/assets/models/metal_stool_01/textures/metal_stool_01_nor_gl_1k.jpg", "start": 1412056, "end": 1474472}, {"filename": "/assets/models/metal_trash_can/metal_trash_can.bin", "start": 1474472, "end": 1852760}, {"filename": "/assets/models/metal_trash_can/metal_trash_can.gltf", "start": 1852760, "end": 1868241}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_arm_1k.jpg", "start": 1868241, "end": 2125534}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_diff_1k.jpg", "start": 2125534, "end": 2289697}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_nor_gl_1k.jpg", "start": 2289697, "end": 2611607}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_rust_arm_1k.jpg", "start": 2611607, "end": 2833629}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_rust_diff_1k.jpg", "start": 2833629, "end": 3102329}, {"filename": "/assets/models/metal_trash_can/textures/metal_trash_can_rust_nor_gl_1k.jpg", "start": 3102329, "end": 3543678}, {"filename": "/assets/models/modern_ceiling_lamp_01/modern_ceiling_lamp_01.bin", "start": 3543678, "end": 3690506}, {"filename": "/assets/models/modern_ceiling_lamp_01/modern_ceiling_lamp_01.gltf", "start": 3690506, "end": 3696683}, {"filename": "/assets/models/modern_ceiling_lamp_01/textures/modern_ceiling_lamp_01_arm_1k.jpg", "start": 3696683, "end": 3741896}, {"filename": "/assets/models/modern_ceiling_lamp_01/textures/modern_ceiling_lamp_01_diff_1k.jpg", "start": 3741896, "end": 3770542}, {"filename": "/assets/models/modern_ceiling_lamp_01/textures/modern_ceiling_lamp_01_nor_gl_1k.jpg", "start": 3770542, "end": 3802372}, {"filename": "/assets/models/modular_airduct_rectangular_01/modular_airduct_rectangular_01.bin", "start": 3802372, "end": 5597488}, {"filename": "/assets/models/modular_airduct_rectangular_01/modular_airduct_rectangular_01.gltf", "start": 5597488, "end": 5634645}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts01_arm_1k.jpg", "start": 5634645, "end": 5882377}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts01_diff_1k.jpg", "start": 5882377, "end": 6065141}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts01_nor_gl_1k.jpg", "start": 6065141, "end": 6129077}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts02_arm_1k.jpg", "start": 6129077, "end": 6317763}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts02_diff_1k.jpg", "start": 6317763, "end": 6470779}, {"filename": "/assets/models/modular_airduct_rectangular_01/textures/modular_airduct_rectangular_01_parts02_nor_gl_1k.jpg", "start": 6470779, "end": 6558900}, {"filename": "/assets/models/modular_industrial_pipes_01/modular_industrial_pipes_01.bin", "start": 6558900, "end": 7074060}, {"filename": "/assets/models/modular_industrial_pipes_01/modular_industrial_pipes_01.gltf", "start": 7074060, "end": 7089074}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group01_arm_1k.jpg", "start": 7089074, "end": 7399133}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group01_diff_1k.jpg", "start": 7399133, "end": 7542630}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group01_nor_gl_1k.jpg", "start": 7542630, "end": 7740796}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group02_arm_1k.jpg", "start": 7740796, "end": 8069190}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group02_diff_1k.jpg", "start": 8069190, "end": 8219319}, {"filename": "/assets/models/modular_industrial_pipes_01/textures/modular_industrial_pipes_01_group02_nor_gl_1k.jpg", "start": 8219319, "end": 8453507}, {"filename": "/assets/models/moon_rock_02/moon_rock_02.bin", "start": 8453507, "end": 8532435}, {"filename": "/assets/models/moon_rock_02/moon_rock_02.gltf", "start": 8532435, "end": 8535217}, {"filename": "/assets/models/moon_rock_02/textures/moon_rock_02_arm_1k.jpg", "start": 8535217, "end": 8564060}, {"filename": "/assets/models/moon_rock_02/textures/moon_rock_02_diff_1k.jpg", "start": 8564060, "end": 8590760}, {"filename": "/assets/models/moon_rock_02/textures/moon_rock_02_nor_gl_1k.jpg", "start": 8590760, "end": 8665990}, {"filename": "/assets/models/mounted_fluorescent_lights/mounted_fluorescent_lights.bin", "start": 8665990, "end": 9217710}, {"filename": "/assets/models/mounted_fluorescent_lights/mounted_fluorescent_lights.gltf", "start": 9217710, "end": 9238781}, {"filename": "/assets/models/mounted_fluorescent_lights/textures/mounted_fluorescent_lights_arm_1k.jpg", "start": 9238781, "end": 9451525}, {"filename": "/assets/models/mounted_fluorescent_lights/textures/mounted_fluorescent_lights_diff_1k.jpg", "start": 9451525, "end": 9508307}, {"filename": "/assets/models/mounted_fluorescent_lights/textures/mounted_fluorescent_lights_emission_1k.jpg", "start": 9508307, "end": 9535291}, {"filename": "/assets/models/mounted_fluorescent_lights/textures/mounted_fluorescent_lights_nor_gl_1k.jpg", "start": 9535291, "end": 9668492}, {"filename": "/assets/models/old_military_crate/old_military_crate.bin", "start": 9668492, "end": 9997496}, {"filename": "/assets/models/old_military_crate/old_military_crate.gltf", "start": 9997496, "end": 10007622}, {"filename": "/assets/models/old_military_crate/textures/old_military_crate_arm_1k.jpg", "start": 10007622, "end": 10232165}, {"filename": "/assets/models/old_military_crate/textures/old_military_crate_diff_1k.jpg", "start": 10232165, "end": 10412904}, {"filename": "/assets/models/old_military_crate/textures/old_military_crate_nor_gl_1k.jpg", "start": 10412904, "end": 10635784}, {"filename": "/assets/models/painted_wooden_bench/painted_wooden_bench.bin", "start": 10635784, "end": 10661228}, {"filename": "/assets/models/painted_wooden_bench/painted_wooden_bench.gltf", "start": 10661228, "end": 10664063}, {"filename": "/assets/models/painted_wooden_bench/textures/painted_wooden_bench_arm_1k.jpg", "start": 10664063, "end": 10846296}, {"filename": "/assets/models/painted_wooden_bench/textures/painted_wooden_bench_diff_1k.jpg", "start": 10846296, "end": 10976167}, {"filename": "/assets/models/painted_wooden_bench/textures/painted_wooden_bench_nor_gl_1k.jpg", "start": 10976167, "end": 11257854}, {"filename": "/assets/models/painted_wooden_chair_01/painted_wooden_chair_01.bin", "start": 11257854, "end": 11294966}, {"filename": "/assets/models/painted_wooden_chair_01/painted_wooden_chair_01.gltf", "start": 11294966, "end": 11297751}, {"filename": "/assets/models/painted_wooden_chair_01/textures/painted_wooden_chair_01_arm_1k.jpg", "start": 11297751, "end": 11442254}, {"filename": "/assets/models/painted_wooden_chair_01/textures/painted_wooden_chair_01_diff_1k.jpg", "start": 11442254, "end": 11606922}, {"filename": "/assets/models/painted_wooden_chair_01/textures/painted_wooden_chair_01_nor_gl_1k.jpg", "start": 11606922, "end": 11747032}, {"filename": "/assets/models/plastic_crate_02/plastic_crate_02.bin", "start": 11747032, "end": 11933880}, {"filename": "/assets/models/plastic_crate_02/plastic_crate_02.gltf", "start": 11933880, "end": 11936827}, {"filename": "/assets/models/plastic_crate_02/textures/plastic_crate_02_arm_1k.jpg", "start": 11936827, "end": 12011277}, {"filename": "/assets/models/plastic_crate_02/textures/plastic_crate_02_diff_1k.jpg", "start": 12011277, "end": 12067894}, {"filename": "/assets/models/plastic_crate_02/textures/plastic_crate_02_nor_gl_1k.jpg", "start": 12067894, "end": 12151457}, {"filename": "/assets/models/portable_generator/portable_generator.bin", "start": 12151457, "end": 13091029}, {"filename": "/assets/models/portable_generator/portable_generator.gltf", "start": 13091029, "end": 13101159}, {"filename": "/assets/models/portable_generator/textures/portable_generator_arm_1k.jpg", "start": 13101159, "end": 13444801}, {"filename": "/assets/models/portable_generator/textures/portable_generator_diff_1k.jpg", "start": 13444801, "end": 13663686}, {"filename": "/assets/models/portable_generator/textures/portable_generator_nor_gl_1k.jpg", "start": 13663686, "end": 13974164}, {"filename": "/assets/models/portable_generator/textures/portable_generator_spec_1k.jpg", "start": 13974164, "end": 13983019}, {"filename": "/assets/models/potted_plant_04/potted_plant_04.bin", "start": 13983019, "end": 14224819}, {"filename": "/assets/models/potted_plant_04/potted_plant_04.gltf", "start": 14224819, "end": 14231900}, {"filename": "/assets/models/potted_plant_04/textures/potted_plant_04_arm_1k.jpg", "start": 14231900, "end": 14290048}, {"filename": "/assets/models/potted_plant_04/textures/potted_plant_04_diff_1k.jpg", "start": 14290048, "end": 14354081}, {"filename": "/assets/models/potted_plant_04/textures/potted_plant_04_nor_gl_1k.jpg", "start": 14354081, "end": 14455593}, {"filename": "/assets/models/power_box_01/power_box_01.bin", "start": 14455593, "end": 15237689}, {"filename": "/assets/models/power_box_01/power_box_01.gltf", "start": 15237689, "end": 15242106}, {"filename": "/assets/models/power_box_01/textures/power_box_01_arm_1k.jpg", "start": 15242106, "end": 15326265}, {"filename": "/assets/models/power_box_01/textures/power_box_01_diff_1k.jpg", "start": 15326265, "end": 15370170}, {"filename": "/assets/models/power_box_01/textures/power_box_01_nor_gl_1k.jpg", "start": 15370170, "end": 15427499}, {"filename": "/assets/models/projector_screen/projector_screen.bin", "start": 15427499, "end": 15696471}, {"filename": "/assets/models/projector_screen/projector_screen.gltf", "start": 15696471, "end": 15703001}, {"filename": "/assets/models/projector_screen/textures/projector_screen_arm_1k.jpg", "start": 15703001, "end": 15866600}, {"filename": "/assets/models/projector_screen/textures/projector_screen_diff_1k.jpg", "start": 15866600, "end": 15923414}, {"filename": "/assets/models/projector_screen/textures/projector_screen_frame_arm_1k.jpg", "start": 15923414, "end": 16158990}, {"filename": "/assets/models/projector_screen/textures/projector_screen_frame_diff_1k.jpg", "start": 16158990, "end": 16250642}, {"filename": "/assets/models/projector_screen/textures/projector_screen_frame_nor_gl_1k.jpg", "start": 16250642, "end": 16390520}, {"filename": "/assets/models/projector_screen/textures/projector_screen_nor_gl_1k.jpg", "start": 16390520, "end": 16504611}, {"filename": "/assets/models/propane_tank/propane_tank.bin", "start": 16504611, "end": 16678791}, {"filename": "/assets/models/propane_tank/propane_tank.gltf", "start": 16678791, "end": 16681524}, {"filename": "/assets/models/propane_tank/textures/propane_tank_arm_1k.jpg", "start": 16681524, "end": 16748597}, {"filename": "/assets/models/propane_tank/textures/propane_tank_diff_1k.jpg", "start": 16748597, "end": 16807761}, {"filename": "/assets/models/propane_tank/textures/propane_tank_nor_gl_1k.jpg", "start": 16807761, "end": 16863961}, {"filename": "/assets/models/rollershutter_door/rollershutter_door.bin", "start": 16863961, "end": 16910153}, {"filename": "/assets/models/rollershutter_door/rollershutter_door.gltf", "start": 16910153, "end": 16915531}, {"filename": "/assets/models/rollershutter_door/textures/rollershutter_door_arm_1k.jpg", "start": 16915531, "end": 17126191}, {"filename": "/assets/models/rollershutter_door/textures/rollershutter_door_diff_1k.jpg", "start": 17126191, "end": 17296820}, {"filename": "/assets/models/rollershutter_door/textures/rollershutter_door_graffiti_diff_1k.jpg", "start": 17296820, "end": 17506809}, {"filename": "/assets/models/rollershutter_door/textures/rollershutter_door_nor_gl_1k.jpg", "start": 17506809, "end": 17663315}, {"filename": "/assets/models/round_wooden_table_01/round_wooden_table_01.bin", "start": 17663315, "end": 17906003}, {"filename": "/assets/models/round_wooden_table_01/round_wooden_table_01.gltf", "start": 17906003, "end": 17910092}, {"filename": "/assets/models/round_wooden_table_01/textures/round_wooden_table_01_arm_1k.jpg", "start": 17910092, "end": 18044946}, {"filename": "/assets/models/round_wooden_table_01/textures/round_wooden_table_01_diff_1k.jpg", "start": 18044946, "end": 18157218}, {"filename": "/assets/models/round_wooden_table_01/textures/round_wooden_table_01_nor_gl_1k.jpg", "start": 18157218, "end": 18208050}, {"filename": "/assets/models/security_camera_01/security_camera_01.bin", "start": 18208050, "end": 18594886}, {"filename": "/assets/models/security_camera_01/security_camera_01.gltf", "start": 18594886, "end": 18599629}, {"filename": "/assets/models/security_camera_01/textures/security_camera_01_arm_1k.jpg", "start": 18599629, "end": 18661046}, {"filename": "/assets/models/security_camera_01/textures/security_camera_01_diff_1k.jpg", "start": 18661046, "end": 18710775}, {"filename": "/assets/models/security_camera_01/textures/security_camera_01_nor_gl_1k.jpg", "start": 18710775, "end": 18751169}, {"filename": "/assets/models/standing_chalkboard_01/standing_chalkboard_01.bin", "start": 18751169, "end": 18851289}, {"filename": "/assets/models/standing_chalkboard_01/standing_chalkboard_01.gltf", "start": 18851289, "end": 18856434}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_board_arm_1k.jpg", "start": 18856434, "end": 18993119}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_board_diff_1k.jpg", "start": 18993119, "end": 19023487}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_board_nor_gl_1k.jpg", "start": 19023487, "end": 19081908}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_frame_arm_1k.jpg", "start": 19081908, "end": 19319500}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_frame_diff_1k.jpg", "start": 19319500, "end": 19455331}, {"filename": "/assets/models/standing_chalkboard_01/textures/standing_chalkboard_01_frame_nor_gl_1k.jpg", "start": 19455331, "end": 19584338}, {"filename": "/assets/models/steel_frame_shelves_01/steel_frame_shelves_01.bin", "start": 19584338, "end": 19726650}, {"filename": "/assets/models/steel_frame_shelves_01/steel_frame_shelves_01.gltf", "start": 19726650, "end": 19729416}, {"filename": "/assets/models/steel_frame_shelves_01/textures/steel_frame_shelves_01_arm_1k.jpg", "start": 19729416, "end": 19983469}, {"filename": "/assets/models/steel_frame_shelves_01/textures/steel_frame_shelves_01_diff_1k.jpg", "start": 19983469, "end": 20117854}, {"filename": "/assets/models/steel_frame_shelves_01/textures/steel_frame_shelves_01_nor_gl_1k.jpg", "start": 20117854, "end": 20176832}, {"filename": "/assets/models/television_02/television_02.bin", "start": 20176832, "end": 20258500}, {"filename": "/assets/models/television_02/television_02.gltf", "start": 20258500, "end": 20261267}, {"filename": "/assets/models/television_02/textures/television_02_arm_1k.jpg", "start": 20261267, "end": 20325021}, {"filename": "/assets/models/television_02/textures/television_02_diff_1k.jpg", "start": 20325021, "end": 20364345}, {"filename": "/assets/models/television_02/textures/television_02_nor_gl_1k.jpg", "start": 20364345, "end": 20410107}, {"filename": "/assets/models/tool_cart/textures/tool_cart_arm_1k.jpg", "start": 20410107, "end": 20675754}, {"filename": "/assets/models/tool_cart/textures/tool_cart_diff_1k.jpg", "start": 20675754, "end": 20865264}, {"filename": "/assets/models/tool_cart/textures/tool_cart_nor_gl_1k.jpg", "start": 20865264, "end": 21116603}, {"filename": "/assets/models/tool_cart/tool_cart.bin", "start": 21116603, "end": 22012263}, {"filename": "/assets/models/tool_cart/tool_cart.gltf", "start": 22012263, "end": 22015007}, {"filename": "/assets/models/trashbag/textures/trashbag_arm_1k.jpg", "start": 22015007, "end": 22277472}, {"filename": "/assets/models/trashbag/textures/trashbag_diff_1k.jpg", "start": 22277472, "end": 22361431}, {"filename": "/assets/models/trashbag/textures/trashbag_nor_gl_1k.jpg", "start": 22361431, "end": 22606418}, {"filename": "/assets/models/trashbag/trashbag.bin", "start": 22606418, "end": 22712734}, {"filename": "/assets/models/trashbag/trashbag.gltf", "start": 22712734, "end": 22715472}, {"filename": "/assets/models/utility_box_01/textures/utility_box_01_arm_1k.jpg", "start": 22715472, "end": 22982122}, {"filename": "/assets/models/utility_box_01/textures/utility_box_01_diff_1k.jpg", "start": 22982122, "end": 23122714}, {"filename": "/assets/models/utility_box_01/textures/utility_box_01_nor_gl_1k.jpg", "start": 23122714, "end": 23267735}, {"filename": "/assets/models/utility_box_01/utility_box_01.bin", "start": 23267735, "end": 23410287}, {"filename": "/assets/models/utility_box_01/utility_box_01.gltf", "start": 23410287, "end": 23413053}, {"filename": "/assets/models/utility_box_02/textures/utility_box_02_arm_1k.jpg", "start": 23413053, "end": 23684623}, {"filename": "/assets/models/utility_box_02/textures/utility_box_02_diff_1k.jpg", "start": 23684623, "end": 23829843}, {"filename": "/assets/models/utility_box_02/textures/utility_box_02_nor_gl_1k.jpg", "start": 23829843, "end": 23980353}, {"filename": "/assets/models/utility_box_02/utility_box_02.bin", "start": 23980353, "end": 24180137}, {"filename": "/assets/models/utility_box_02/utility_box_02.gltf", "start": 24180137, "end": 24182901}, {"filename": "/assets/models/vintage_microscope/textures/vintage_microscope_arm_1k.jpg", "start": 24182901, "end": 24287558}, {"filename": "/assets/models/vintage_microscope/textures/vintage_microscope_diff_1k.jpg", "start": 24287558, "end": 24352982}, {"filename": "/assets/models/vintage_microscope/textures/vintage_microscope_nor_gl_1k.jpg", "start": 24352982, "end": 24390776}, {"filename": "/assets/models/vintage_microscope/vintage_microscope.bin", "start": 24390776, "end": 25092868}, {"filename": "/assets/models/vintage_microscope/vintage_microscope.gltf", "start": 25092868, "end": 25107868}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_accessories_arm_1k.jpg", "start": 25107868, "end": 25464171}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_accessories_diff_1k.jpg", "start": 25464171, "end": 25679253}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_accessories_nor_gl_1k.jpg", "start": 25679253, "end": 25914365}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_arm_1k.jpg", "start": 25914365, "end": 26265787}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_diff_1k.jpg", "start": 26265787, "end": 26485188}, {"filename": "/assets/models/vintage_radio_transceiver/textures/vintage_radio_transceiver_nor_gl_1k.jpg", "start": 26485188, "end": 26721747}, {"filename": "/assets/models/vintage_radio_transceiver/vintage_radio_transceiver.bin", "start": 26721747, "end": 28461771}, {"filename": "/assets/models/vintage_radio_transceiver/vintage_radio_transceiver.gltf", "start": 28461771, "end": 28487619}, {"filename": "/assets/models/wall_clock/textures/wall_clock_arm_1k.jpg", "start": 28487619, "end": 28544607}, {"filename": "/assets/models/wall_clock/textures/wall_clock_diff_1k.jpg", "start": 28544607, "end": 28585732}, {"filename": "/assets/models/wall_clock/textures/wall_clock_glass_arm_1k.jpg", "start": 28585732, "end": 28620449}, {"filename": "/assets/models/wall_clock/textures/wall_clock_nor_gl_1k.jpg", "start": 28620449, "end": 28655550}, {"filename": "/assets/models/wall_clock/wall_clock.bin", "start": 28655550, "end": 28787962}, {"filename": "/assets/models/wall_clock/wall_clock.gltf", "start": 28787962, "end": 28796970}, {"filename": "/assets/models/wooden_bookshelf_worn/textures/wooden_bookshelf_worn_arm_1k.jpg", "start": 28796970, "end": 29059286}, {"filename": "/assets/models/wooden_bookshelf_worn/textures/wooden_bookshelf_worn_diff_1k.jpg", "start": 29059286, "end": 29326988}, {"filename": "/assets/models/wooden_bookshelf_worn/textures/wooden_bookshelf_worn_nor_gl_1k.jpg", "start": 29326988, "end": 29716578}, {"filename": "/assets/models/wooden_bookshelf_worn/wooden_bookshelf_worn.bin", "start": 29716578, "end": 29984542}, {"filename": "/assets/models/wooden_bookshelf_worn/wooden_bookshelf_worn.gltf", "start": 29984542, "end": 29987391}, {"filename": "/assets/models/wooden_crate_01/textures/wooden_crate_01_arm_1k.jpg", "start": 29987391, "end": 30263129}, {"filename": "/assets/models/wooden_crate_01/textures/wooden_crate_01_diff_1k.jpg", "start": 30263129, "end": 30455939}, {"filename": "/assets/models/wooden_crate_01/textures/wooden_crate_01_nor_gl_1k.jpg", "start": 30455939, "end": 30627625}, {"filename": "/assets/models/wooden_crate_01/wooden_crate_01.bin", "start": 30627625, "end": 30817033}, {"filename": "/assets/models/wooden_crate_01/wooden_crate_01.gltf", "start": 30817033, "end": 30822645}, {"filename": "/assets/models/wooden_crate_02/textures/wooden_crate_02_arm_1k.jpg", "start": 30822645, "end": 31129846}, {"filename": "/assets/models/wooden_crate_02/textures/wooden_crate_02_diff_1k.jpg", "start": 31129846, "end": 31328114}, {"filename": "/assets/models/wooden_crate_02/textures/wooden_crate_02_nor_gl_1k.jpg", "start": 31328114, "end": 31501820}, {"filename": "/assets/models/wooden_crate_02/wooden_crate_02.bin", "start": 31501820, "end": 31651884}, {"filename": "/assets/models/wooden_crate_02/wooden_crate_02.gltf", "start": 31651884, "end": 31656034}, {"filename": "/assets/models/worn_metal_rack/textures/worn_metal_rack_arm_1k.jpg", "start": 31656034, "end": 31920653}, {"filename": "/assets/models/worn_metal_rack/textures/worn_metal_rack_diff_1k.jpg", "start": 31920653, "end": 32100077}, {"filename": "/assets/models/worn_metal_rack/textures/worn_metal_rack_nor_gl_1k.jpg", "start": 32100077, "end": 32232027}, {"filename": "/assets/models/worn_metal_rack/worn_metal_rack.bin", "start": 32232027, "end": 32501427}, {"filename": "/assets/models/worn_metal_rack/worn_metal_rack.gltf", "start": 32501427, "end": 32504223}], "remote_package_size": 32504223});

  })();
