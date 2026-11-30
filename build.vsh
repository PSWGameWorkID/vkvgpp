#!/usr/bin/env -S v -raw-vsh-tmp-prefix "ignorebuildtool_crosslauncher_build_util" run

import build

const args = arguments()
const is_prod = args.contains('-prod')
const cmake_preset = if is_prod { 'MinSizeRel' } else { 'Debug' }
const buildroot_dir = join_path(abs_path('.'), '.build')
const build_dir = join_path(buildroot_dir, cmake_preset)

fn execsh(prog string, args []string, env map[string]string) ! {
	p_path := if is_abs_path(prog) { prog } else { find_abs_path_of_executable(prog)! }
	if !exists(p_path) {
		return error('${prog} not exists')
	}
	mut all_env := environ()

	for k, v in env {
		all_env[k] = v
	}

	mut proc := new_process(p_path)
	proc.set_args(args)
	proc.set_environment(all_env)
	proc.run()
	proc.wait()

	if proc.code != 0 {
		return error('${prog} exits with code ${proc.code} : ${proc.err}')
	}
	return
}

fn do_conf(_ build.Task) ! {
	execsh('cmake', ['-B', build_dir, '-S', '.', '-DCMAKE_BUILD_TYPE=${cmake_preset}',
		'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON', '-DVKVGPP_BUILD_EXAMPLES=ON', '-DENABLE_GTESTS=OFF',
		'-DVKVG_BUILD_TESTS=OFF', '-DVKVG_BUILD_DOCS=OFF'], {})!
	return
}

fn do_build(_ build.Task) ! {
	execsh('cmake', ['--build', build_dir], {})!
	return
}

fn do_run(_ build.Task) ! {
	execsh(join_path(build_dir, 'vkvgpp_example'), [], {})!
	return
}

mut ctx := build.context(default: 'build')

ctx.task(
	name: 'configure'
	run:  do_conf
)

ctx.task(
	name:    'build'
	depends: ['configure']
	run:     do_build
)

ctx.task(
	name:    'run_example'
	depends: ['do_build']
	run:     do_run
)

ctx.run()
