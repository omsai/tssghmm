project('tssghmm', 'c', version : '0.1-dev', default_options : ['c_std=c99'])
ghmm = dependency('ghmm')
cc = meson.get_compiler('c')
libm = cc.find_library('m', required : true)
lib = library('tsshmm',
	      ['models.c',
	       'compare.c'],
	      dependencies : [ghmm, libm])

test('tss model initializes and prints',
     executable('test-init', 'test-init.c',
		link_with : lib, dependencies : ghmm),
     suite : 'smoke')

test('tss training is monotonic',
     executable('test-monotonic', 'test-monotonic.c',
		link_with : lib, dependencies : ghmm),
     suite : 'train')

test('tss training is stable',
     executable('test-stable', 'test-stable.c',
		link_with : lib, dependencies : ghmm),
     suite : 'train')

test('tss training converges',
     executable('test-converge', 'test-converge.c',
		link_with : lib, dependencies : ghmm),
     suite : 'train')

test('tss training convergence from random initial values',
     executable('test-converge-random', 'test-converge-random.c',
		link_with : lib, dependencies : ghmm),
     suite : 'train')

test('tss training convergence within maximum sequence size limit',
     executable('test-converge-limit', 'test-converge-limit.c',
		link_with : lib, dependencies : ghmm),
     timeout : 0,
     suite : 'slow')
