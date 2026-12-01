// Ghidra headless post-script: sets up the LD2410S V1.1.1 memory map, names the functions and globals found in
// the analysis, and writes the decompiled C: application code to ld2410s_fw_v1.1.1.c, library code to one file per
// library (LIBS below and column 5 of the names file).
// Args: <rw.bin> <fw_disasm_functions.txt> <output dir> [function_names.tsv]
// function_names.tsv: address, name, confidence, reason[, library file], tab-separated.
// @category LD2410S

import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.SourceType;

public class Ld2410sDecompile extends GhidraScript {

  // Code addresses (Thumb bit cleared) -> names used in the analysis.
  static final Object[][] FUNCS = {
      {0x08002CD4L, "Reset_Handler"}, {0x08002CE6L, "Default_Handler"},
      {0x080036F0L, "__scatterload_decompress"},
      {0x08002D68L, "memcpy"}, {0x08002D9AL, "__aeabi_memclr"}, {0x08002D8CL, "__aeabi_memset"},
      {0x08002D9EL, "memset"}, {0x08002CF0L, "__aeabi_uidiv"}, {0x08002D1CL, "__aeabi_idiv"},
      {0x08002D44L, "rand"}, {0x0800322CL, "__aeabi_uldivmod"}, {0x0800328CL, "__aeabi_llsl"},
      {0x080032ACL, "__aeabi_llsr"}, {0x080032CEL, "__aeabi_lasr"}, {0x0800ECCCL, "sqrtf"},
      {0x08002DB0L, "__aeabi_fadd"}, {0x08002E52L, "__aeabi_fsub"}, {0x08002E62L, "__aeabi_fmul"},
      {0x08002EDCL, "__aeabi_fdiv"}, {0x08002F58L, "__aeabi_dadd"}, {0x080030D8L, "__aeabi_fcmplt"},
      {0x08003110L, "__aeabi_i2f"}, {0x08003134L, "__aeabi_f2iz"}, {0x08003166L, "__aeabi_f2uiz"},
      {0x080031CCL, "__aeabi_f2d"}, {0x080031F4L, "__aeabi_d2f"},
      {0x0800EB28L, "log10f"}, {0x0800D656L, "arm_sqrt_f32"}, {0x0800D5F8L, "arm_cmplx_mag_f32"},
      // UART command handlers (dispatcher table 0x20000150)
      {0x08004E48L, "cmd_00FF_enable_config"}, {0x08004EC4L, "cmd_00FE_end_config"},
      {0x08004D08L, "cmd_0000_read_fw_version"}, {0x08005148L, "cmd_0010_write_serial"},
      {0x08004C88L, "cmd_0011_read_serial"}, {0x08004D78L, "cmd_0009_007A_auto_threshold_output_mode"},
      {0x08003BC4L, "cmd_0070_72_74_76_78_write_param_group"},
      {0x0800468CL, "cmd_0071_73_75_77_79_read_param_group"},
      {0x08005028L, "cmd_0001_radar_reg_write_verify"}, {0x08004B78L, "cmd_0002_radar_reg_bulk_read"},
      {0x08004F24L, "cmd_0012_write_eng_params"},
      // IAP table 0x20000240
      {0x08006640L, "iap_60_ready_query"}, {0x0800668CL, "iap_61_read_flag"},
      {0x08006744L, "iap_64_erase_and_reboot"}, {0x080066ECL, "iap_65_read_chip_uid"},
      {0x0800AC20L, "iap_build_ack"}, {0x0800AF64L, "iap_precondition"}, {0x0800751EL, "iap_flag_read"},
      {0x080082E0L, "read_chip_uid"}, {0x0800B4BCL, "system_reset"}, {0x0800B4D0L, "system_reset_fault_path"},
      // Reports and signal chain
      {0x08006D20L, "build_report_frame"}, {0x0800775CL, "select_report_type"},
      {0x0800C144L, "float_to_u16_scaled"}, {0x0800C804L, "on_radar_frame"},
      {0x0800D8A8L, "mti_clutter_removal"}, {0x0800AF80L, "coherent_average"},
      {0x080070E4L, "copy_to_output_and_distance"},
      {0x0800CDBCL, "detect_target"}, {0x0800B4ECL, "detect_mode0_2_local_max"},
      {0x0800C7B0L, "history_shift_push"}, {0x0800B1F0L, "distance_average"},
      // Radar SPI register access
      {0x0800ABC0L, "radar_reg_write"}, {0x0800AB64L, "radar_reg_read"},
      {0x0800DF38L, "radar_reg_write_via_fn"}, {0x0800DF04L, "radar_reg_read_via_fn"},
      // UART RX path and init
      {0x0800D5B0L, "USART_IRQHandler"}, {0x0800D5D4L, "uart_rx_isr_body"}, {0x0800A870L, "uart_rx_store"},
      {0x0800440CL, "uart_rx_poll"}, {0x0800A854L, "uart_rx_swap_buffer"}, {0x08004454L, "cmd_parse"},
      {0x080043F4L, "config_init"}, {0x0800AD44L, "load_default_thresholds"},
  };

  // Library code: output file -> header line. Functions go there by name (LIB_OF) or by column 5 of the names file.
  static final String[][] LIBS = {
      {"startup.c", "Startup code: vector handlers and ARM C library scatter-load (__main) from the ARM Compiler library."},
      {"rt_aeabi.c", "ARM run-time ABI helpers (soft-float, integer division, 64-bit shifts) from the ARM Compiler library."},
      {"string.c", "C library <string.h> (ARM Compiler library)."},
      {"stdlib.c", "C library <stdlib.h> (ARM Compiler library)."},
      {"stdio.c", "C library <stdio.h>: printf from ARM microlib (fputc is the firmware's own UART retarget)."},
      {"math.c", "C library <math.h> and its internal helpers, including __set_errno (ARM Compiler library)."},
      {"arm_math.c", "CMSIS-DSP library <arm_math.h>."},
      {"core_cm0plus.c", "CMSIS core functions from core_cm0plus.h (NVIC, SysTick)."},
      {"system_py32f0xx.c", "CMSIS device system file of the Puya PY32F030 (SystemInit)."},
      {"py32f0xx_hal.c", "Puya PY32F0xx HAL: init, tick and delay."},
      {"py32f0xx_hal_cortex.c", "Puya PY32F0xx HAL: NVIC and SysTick wrappers."},
      {"py32f0xx_hal_rcc.c", "Puya PY32F0xx HAL: RCC (clocks) and RCCEx."},
      {"py32f0xx_hal_flash.c", "Puya PY32F0xx HAL: FLASH erase and program."},
      {"py32f0xx_hal_gpio.c", "Puya PY32F0xx HAL: GPIO and EXTI line handler."},
      {"py32f0xx_hal_dma.c", "Puya PY32F0xx HAL: DMA."},
      {"py32f0xx_hal_spi.c", "Puya PY32F0xx HAL: SPI (two copies of HAL_SPI_Init/DeInit are in the image)."},
      {"py32f0xx_hal_tim.c", "Puya PY32F0xx HAL: TIM base and its weak callbacks."},
      {"py32f0xx_hal_lptim.c", "Puya PY32F0xx HAL: LPTIM."},
      {"py32f0xx_hal_pwr.c", "Puya PY32F0xx HAL: PWR stop mode."},
      {"py32f0xx_hal_uart.c", "Puya PY32F0xx HAL: UART."},
      {"py32f0xx_hal_msp.c", "MSP init/deinit (pins, clocks, NVIC for each peripheral): the project file from the PY32 template."},
  };
  static final String[][] LIB_OF = {
      {"Reset_Handler", "startup.c"}, {"Default_Handler", "startup.c"}, {"__scatterload_decompress", "startup.c"},
      {"memcpy", "string.c"}, {"memset", "string.c"}, {"__aeabi_memclr", "string.c"}, {"__aeabi_memset", "string.c"},
      {"rand", "stdlib.c"}, {"log10f", "math.c"}, {"sqrtf", "math.c"},
      {"arm_cmplx_mag_f32", "arm_math.c"}, {"arm_sqrt_f32", "arm_math.c"},
  };

  // Soft-float ABI signatures: return type, then parameter types. f=float d=double i=int u=uint p=pointer v=void.
  // Floats travel in core registers (r0..r3, doubles in pairs); the default Cortex spec would put them in s0.
  static final String[][] SIGS = {
      {"__aeabi_fadd", "fff"}, {"__aeabi_fsub", "fff"}, {"__aeabi_fmul", "fff"}, {"__aeabi_fdiv", "fff"},
      {"__aeabi_dadd", "ddd"}, {"__aeabi_fcmplt", "iff"}, {"__aeabi_i2f", "fi"}, {"__aeabi_f2iz", "if"},
      {"__aeabi_f2uiz", "uf"}, {"__aeabi_f2d", "df"}, {"__aeabi_d2f", "fd"}, {"log10f", "ff"}, {"sqrtf", "ff"},
      {"arm_sqrt_f32", "ifp"}, {"arm_cmplx_mag_f32", "vppu"}, {"memcpy", "pppu"}, {"__aeabi_memclr", "vpu"},
      {"__aeabi_memset", "vpui"}, {"memset", "ppiu"}, {"__aeabi_uidiv", "uuu"}, {"__aeabi_idiv", "iii"},
      {"history_shift_push", "vppuu"}, {"distance_average", "upu"},
  };

  private PrintWriter open(String dir, String name, String what) throws IOException {
    PrintWriter w = new PrintWriter(new FileWriter(new File(dir, name)));
    w.println("// " + what);
    w.println("// Ghidra " + getGhidraVersion() + " decompiler output (pseudo-C), made by tools/ghidra/Ld2410sDecompile.java.");
    w.println("// Not compilable. Names come from the analysis and from tools/ghidra/function_names.tsv.");
    w.println("#include \"ghidra_types.h\"\n");
    return w;
  }

  private DataType type(char c) {
    switch (c) {
      case 'f': return FloatDataType.dataType;
      case 'd': return DoubleDataType.dataType;
      case 'i': return IntegerDataType.dataType;
      case 'u': return UnsignedIntegerDataType.dataType;
      case 'p': return PointerDataType.dataType;
      case 'b': return ByteDataType.dataType;
      case 'h': return UnsignedShortDataType.dataType;
      default: return VoidDataType.dataType;
    }
  }

  private VariableStorage regs(char c, int first) throws Exception {
    Register lo = currentProgram.getRegister("r" + first);
    if (c == 'd') return new VariableStorage(currentProgram, currentProgram.getRegister("r" + (first + 1)), lo);
    return new VariableStorage(currentProgram, lo);
  }

  private void applySignature(String name, String sig) throws Exception {
    List<Function> fns = getGlobalFunctions(name);
    if (fns.isEmpty()) {
      println("WARN: no function " + name + " for signature");
      return;
    }
    char rc = sig.charAt(0);
    ReturnParameterImpl ret = rc == 'v'
        ? new ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, currentProgram)
        : new ReturnParameterImpl(type(rc), regs(rc, 0), currentProgram);
    List<ParameterImpl> params = new ArrayList<>();
    int r = 0;
    for (int i = 1; i < sig.length(); i++) {
      char c = sig.charAt(i);
      if (c == 'd' && (r & 1) != 0) r++;  // doubles start on an even register
      params.add(new ParameterImpl("p" + i, type(c), regs(c, r), currentProgram));
      r += c == 'd' ? 2 : 1;
    }
    fns.get(0).updateFunction(null, ret, params, Function.FunctionUpdateType.CUSTOM_STORAGE, true,
        SourceType.USER_DEFINED);
  }

  // Globals whose type is clear from the code: address, element type (see type()), element count.
  static final Object[][] TYPES = {
      {0x200000F0L, 'b', 64}, {0x20000D3CL, 'b', 16}, {0x20000EDCL, 'f', 32}, {0x20001270L, 'f', 32},
      {0x200012F0L, 'f', 16}, {0x20001484L, 'h', 10}, {0x200016F0L, 'h', 3}, {0x20001708L, 'b', 128},
      {0x20001788L, 'u', 1},
  };

  // RAM / flash globals.
  static final Object[][] DATA = {
      {0x200000D8L, "g_cfg"}, {0x200000F0L, "g_default_trigger_thresholds"},
      {0x20000150L, "g_cmd_table"}, {0x20000240L, "g_iap_table"},
      {0x200002CCL, "g_autothr_history"}, {0x2000099CL, "g_raw_chirps"}, {0x20000C8CL, "g_output"},
      {0x20000D3CL, "g_active_thresholds"}, {0x20000EDCL, "g_mti_background"},
      {0x200011E4L, "g_rx_work_buf"}, {0x20001270L, "g_avg_bins"}, {0x200012F0L, "g_energy"},
      {0x20001484L, "g_distance_history"}, {0x2000149CL, "g_work_config"},
      {0x200015D0L, "g_spi_ctx"}, {0x20001640L, "g_radar_reg_fns"}, {0x2000164BL, "g_uart_tx_buf"},
      {0x20001648L, "g_rx_err_flag"}, {0x200016CBL, "g_distance_history_idx"},
      {0x200016F0L, "g_eng_params"}, {0x200016FCL, "g_rx_idle_flag"},
      {0x20001708L, "g_rx_buf"}, {0x20001788L, "g_rx_idx"},
      {0x0800ED58L, "g_radar_reg_fn_descriptor"}, {0x0800F208L, "g_scatterload_table"},
      {0x0800F400L, "g_flash_iap_page"}, {0x0800F800L, "g_flash_param_page"},
      // Switch cases inside detect_target, not functions.
      {0x0800CE04L, "detect_mode1_first_over"}, {0x0800CE74L, "detect_mode3_auto_threshold"},
  };

  @Override
  protected void run() throws Exception {
    String[] args = getScriptArgs();
    Memory mem = currentProgram.getMemory();

    byte[] rw = Files.readAllBytes(Paths.get(args[0]));
    MemoryBlock b = mem.createInitializedBlock("RAM_DATA", toAddr(0x20000000L),
        new ByteArrayInputStream(rw), rw.length, monitor, false);
    b.setPermissions(true, true, false);
    b = mem.createUninitializedBlock("RAM_BSS", toAddr(0x20000000L + rw.length), 0x2000 - rw.length, false);
    b.setPermissions(true, true, false);
    b = mem.createUninitializedBlock("FLASH_PARAM", toAddr(0x0800F400L), 0xC00, false);
    b.setPermissions(true, false, false);
    for (long[] p : new long[][] {{0x40000000L, 0x30000L}, {0xE000E000L, 0x1000L}}) {
      b = mem.createUninitializedBlock(String.format("PERIPH_%08X", p[0]), toAddr(p[0]), p[1], false);
      b.setPermissions(true, true, false);
      b.setVolatile(true);
    }
    mem.getBlock(toAddr(0x08002C00L)).setPermissions(true, false, true);

    // Vector table: 48 words at the image base.
    Set<Long> entries = new TreeSet<>();
    for (int i = 1; i < 48; i++) {
      long v = getInt(toAddr(0x08002C00L + 4L * i)) & 0xFFFFFFFFL;
      if (v != 0) {
        entries.add(v & ~1L);
        if (i >= 16 && (v & ~1L) != 0x08002CE6L)
          createFunction(toAddr(v & ~1L), String.format("IRQ%d_Handler", i - 16));
      }
    }
    String[] core = {null, null, "NMI_Handler", "HardFault_Handler", null, null, null, null, null, null, null,
        "SVC_Handler", null, null, "PendSV_Handler", "SysTick_Handler"};
    for (int i = 2; i < 16; i++) {
      long v = getInt(toAddr(0x08002C00L + 4L * i)) & 0xFFFFFFFFL;
      if (v != 0 && core[i] != null && (v & ~1L) != 0x08002CE6L)
        createFunction(toAddr(v & ~1L), core[i]);
    }

    // Seed the functions found by the capstone pass, then the named ones.
    Pattern p = Pattern.compile("^----- func_([0-9a-f]{8}) -----$");
    for (String line : Files.readAllLines(Paths.get(args[1]))) {
      Matcher m = p.matcher(line);
      if (m.matches()) entries.add(Long.parseLong(m.group(1), 16));
    }
    for (Object[] f : FUNCS) entries.add((Long) f[0]);
    for (long a : entries) {
      Address addr = toAddr(a);
      if (getFunctionContaining(addr) == null) {
        disassemble(addr);
        createFunction(addr, null);
      }
    }
    analyzeAll(currentProgram);

    Map<String, String> libOf = new HashMap<>();
    for (String[] l : LIB_OF) libOf.put(l[0], l[1]);
    if (args.length > 3) {
      for (String line : Files.readAllLines(Paths.get(args[3]))) {
        String[] c = line.split("\t");
        if (c.length < 4 || line.startsWith("#")) continue;
        Address addr = toAddr(Long.decode(c[0]));
        Function fn = getFunctionAt(addr);
        if (fn == null) {
          println("WARN: no function at " + addr + " for " + c[1]);
          continue;
        }
        fn.setName(c[1], SourceType.USER_DEFINED);
        fn.setComment("Name: " + c[2] + " confidence. " + c[3]);
        if (c.length > 4 && !c[4].isEmpty()) libOf.put(c[1], c[4]);
      }
    }
    for (Object[] f : FUNCS) {
      Address addr = toAddr((Long) f[0]);
      Function fn = getFunctionAt(addr);
      if (fn == null) fn = createFunction(addr, null);
      if (fn != null) fn.setName((String) f[1], SourceType.USER_DEFINED);
      else println("WARN: no function at " + addr + " for " + f[1]);
    }
    for (String[] s : SIGS) applySignature(s[0], s[1]);
    for (Object[] d : DATA) createLabel(toAddr((Long) d[0]), (String) d[1], true, SourceType.USER_DEFINED);
    for (Object[] t : TYPES) {
      Address a = toAddr((Long) t[0]);
      DataType dt = type((Character) t[1]);
      int n = (Integer) t[2];
      if (n > 1) dt = new ArrayDataType(dt, n, dt.getLength());
      clearListing(a, a.add(dt.getLength() - 1));
      createData(a, dt);
    }

    // Type literal-pool words that hold an address as pointers, so the decompiler shows the global's name
    // instead of DAT_<pool address>. Plain constants (masks, floats) fall outside every block and stay as they are.
    MemoryBlock flash = mem.getBlock(toAddr(0x08002C00L));
    int pointers = 0;
    for (Instruction ins : currentProgram.getListing().getInstructions(true)) {
      for (Reference ref : ins.getReferencesFrom()) {
        Address pool = ref.getToAddress();
        if (!ref.getReferenceType().isRead() || !flash.contains(pool) || getInstructionContaining(pool) != null)
          continue;
        Address target = toAddr(getInt(pool) & 0xFFFFFFFFL);
        Data existing = getDataAt(pool);
        if (mem.contains(target) && (existing == null || Undefined.isUndefined(existing.getDataType()))) {
          clearListing(pool, pool.add(3));
          Data ptr = createData(pool, PointerDataType.dataType);
          MutabilitySettingsDefinition.DEF.setChoice(ptr, MutabilitySettingsDefinition.CONSTANT);
          pointers++;
        }
      }
    }
    println("LD2410S: " + pointers + " literal-pool pointers typed");

    DecompInterface ifc = new DecompInterface();
    DecompileOptions opts = new DecompileOptions();
    opts.grabFromProgram(currentProgram);
    opts.setRespectReadOnly(true);
    ifc.setOptions(opts);
    ifc.openProgram(currentProgram);
    int ok = 0, fail = 0;
    Map<String, PrintWriter> outs = new LinkedHashMap<>();
    String app = "ld2410s_fw_v1.1.1.c";
    outs.put(app, open(args[2], app, "Application code of the LD2410S firmware V1.1.1."));
    for (String[] l : LIBS) outs.put(l[0], open(args[2], l[0], l[1]));
    for (Function fn : currentProgram.getFunctionManager().getFunctions(true)) {
      String file = libOf.getOrDefault(fn.getName(), fn.getName().startsWith("__aeabi_") ? "rt_aeabi.c" : app);
      PrintWriter out = outs.get(file);
      if (out == null) throw new IllegalArgumentException("unknown library file " + file + " for " + fn.getName());
      DecompileResults r = ifc.decompileFunction(fn, 120, monitor);
      out.printf("// ===== %s @ %s =====%n", fn.getName(), fn.getEntryPoint());
      if (r.decompileCompleted()) {
        out.println(r.getDecompiledFunction().getC());
        ok++;
      } else {
        out.println("// decompile failed: " + r.getErrorMessage() + "\n");
        fail++;
      }
    }
    for (PrintWriter w : outs.values()) w.close();
    ifc.dispose();
    println(String.format("LD2410S: %d functions decompiled, %d failed", ok, fail));
  }
}
